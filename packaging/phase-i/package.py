"""Assemble the six VSTi-FX 0.3.0 packages from independently qualified bundles."""
import argparse
import gzip
import hashlib
import io
import json
import lzma
from pathlib import Path, PurePosixPath
import re
import shutil
import stat
import struct
import subprocess
import tarfile
import zipfile


VERSION = "0.3.0"
RELEASE = f"VSTi-FX-{VERSION}"
HERE = Path(__file__).resolve().parent
DEB_NAME = "vsti-fx"
DEB_REVISION = 2
DOCS = (
    "README-DE.md", "README-EN.md", "INSTALLATION-DE.md", "INSTALLATION-EN.md",
    "CHANGELOG.md", "LICENSE", "THIRD_PARTY_NOTICES.md",
    "Bekannte-Einschraenkungen.md", "Known-Limitations.md",
)
LINUX_LIBRARIES = {
    "ld-linux-x86-64.so.2": "libc6 (>= 2.38)", "libc.so.6": "libc6 (>= 2.38)",
    "libm.so.6": "libc6 (>= 2.38)", "libpthread.so.0": "libc6 (>= 2.38)",
    "libdl.so.2": "libc6 (>= 2.38)", "librt.so.1": "libc6 (>= 2.38)",
    "libgcc_s.so.1": "libgcc-s1", "libstdc++.so.6": "libstdc++6 (>= 13.1)",
    "libfontconfig.so.1": "libfontconfig1", "libfreetype.so.6": "libfreetype6",
    "libatomic.so.1": "libatomic1",
}
# JUCE opens these X11 libraries dynamically for the editor.
GUI_LIBRARIES = ("libx11-6", "libxext6", "libxinerama1", "libxrandr2", "libxcursor1")


def require(condition, explanation):
    if not condition:
        raise ValueError(explanation)


def sha(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def write_manifest(path, root, files):
    path.write_text(
        "".join(f"{sha(file)}  {file.relative_to(root).as_posix()}\n" for file in sorted(files)),
        encoding="utf-8", newline="\n",
    )


def parse_elf(path):
    data = path.read_bytes()
    require(data[:6] == b"\x7fELF\x02\x01", f"{path.name}: expected a 64-bit little-endian ELF file")
    require(struct.unpack_from("<HH", data, 16) == (3, 62), f"{path.name}: expected an x86-64 shared object")
    shoff = struct.unpack_from("<Q", data, 40)[0]
    shsize, shcount = struct.unpack_from("<HH", data, 58)
    sections = [struct.unpack_from("<IIQQQQIIQQ", data, shoff + i * shsize) for i in range(shcount)]
    dynamic = next(section for section in sections if section[1] == 6)
    strings = sections[dynamic[6]][4]
    needed = set()
    for pos in range(dynamic[4], dynamic[4] + dynamic[5], 16):
        tag, value = struct.unpack_from("<qQ", data, pos)
        require(tag not in (15, 29), f"{path.name}: unexpected RPATH/RUNPATH")
        if tag == 1:
            start = strings + value
            needed.add(data[start:data.index(b"\0", start)].decode("ascii"))
    return needed


def verify_bundles(root, plugins, platform):
    names = {p["name"] + ".vst3" for p in plugins}
    require({p.name for p in root.iterdir()} == names, f"{platform}: unexpected input inventory")
    needed = set()
    provenance = {}
    for plugin in plugins:
        bundle = root / (plugin["name"] + ".vst3")
        expected = plugin[platform]
        files = {f.relative_to(bundle).as_posix(): f for f in bundle.rglob("*") if f.is_file()}
        require(set(files) == set(expected), f"{bundle.name}: unexpected bundle layout")
        for relative, file in files.items():
            require(not file.is_symlink() and sha(file) == expected[relative], f"Unqualified bundle member: {file.name}")
        metadata = files["Contents/Resources/moduleinfo.json"]
        info = json.loads(re.sub(r",(\s*[}\]])", r"\1", metadata.read_text(encoding="utf-8")))
        require(info["Name"] == plugin["name"] and info["Version"] == VERSION, f"{bundle.name}: name/version")
        ids = {c["Category"]: c["CID"] for c in info["Classes"]}
        require(ids == {"Audio Module Class": plugin["component"], "Component Controller Class": plugin["controller"]},
                f"{bundle.name}: class IDs")
        require(all(c["SDKVersion"] == "VST 3.8.0" and c["Version"] == VERSION for c in info["Classes"]),
                f"{bundle.name}: SDK/version")
        payload = next(f for f in files.values() if f != metadata)
        if platform == "windows":
            with payload.open("rb") as stream:
                dos = stream.read(64)
                require(dos[:2] == b"MZ", f"{bundle.name}: missing PE header")
                stream.seek(struct.unpack_from("<I", dos, 60)[0])
                require(stream.read(6) == b"PE\0\0\x64\x86", f"{bundle.name}: not AMD64")
        else:
            imports = parse_elf(payload)
            needed.update(imports)
            provenance[plugin["name"]] = sorted(imports)
    return needed, provenance


def files_beneath(root):
    return [p for p in root.rglob("*") if p.is_file()]


def select_mode(relative, directory):
    if directory or relative.suffix == ".so":
        return 0o755
    return 0o644


def make_tar(root, stream, archive_format=tarfile.PAX_FORMAT):
    with tarfile.open(fileobj=stream, mode="w", format=archive_format) as archive:
        for path in sorted(root.rglob("*")):
            relative = PurePosixPath(path.relative_to(root).as_posix())
            item = tarfile.TarInfo("./" + str(relative))
            directory = path.is_dir()
            item.type = tarfile.DIRTYPE if directory else tarfile.REGTYPE
            item.uid = item.gid = 0
            item.uname = item.gname = "root"
            item.mode = select_mode(relative, directory)
            if directory:
                archive.addfile(item)
            else:
                item.size = path.stat().st_size
                with path.open("rb") as source:
                    archive.addfile(item, source)


def make_zip(root, destination):
    with zipfile.ZipFile(destination, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=8) as archive:
        for path in sorted(root.rglob("*")):
            directory = path.is_dir()
            relative = path.relative_to(root).as_posix()
            entry = zipfile.ZipInfo(relative + ("/" if directory else ""))
            entry.create_system = 3
            entry.external_attr = ((stat.S_IFDIR | 0o755) if directory else (stat.S_IFREG | 0o644)) << 16
            archive.writestr(entry, b"" if directory else path.read_bytes(), compress_type=zipfile.ZIP_DEFLATED)


def ar_member(archive, name, payload):
    header = f"{name+'/':<16}{0:<12}{0:<6}{0:<6}{0o100644:o}".ljust(48) + f"{len(payload):<10}\x60\n"
    require(len(header) == 60, "Invalid Debian ar member")
    archive.write(header.encode("ascii"))
    archive.write(payload)
    if len(payload) % 2:
        archive.write(b"\n")


def make_deb(tree, control_root, destination, needed):
    require(needed <= LINUX_LIBRARIES.keys(), f"Unmapped Linux dependencies: {needed - LINUX_LIBRARIES.keys()}")
    depends = sorted(set(LINUX_LIBRARIES[k] for k in needed).union(GUI_LIBRARIES))
    installed_kib = (sum(x.stat().st_size for x in files_beneath(tree)) + 1023) // 1024
    control_root.mkdir()
    (control_root / "control").write_text(
        f"Package: {DEB_NAME}\nVersion: {VERSION}-{DEB_REVISION}\nArchitecture: amd64\n"
        f"Maintainer: VSTi-FX Project <vstifx@example.invalid>\n"
        f"Section: sound\nPriority: optional\nInstalled-Size: {installed_kib}\n"
        f"Depends: {', '.join(depends)}\n"
        "Description: VSTi-FX VST3 audio effects and analyzers\n"
        " 18 native x86-64 plug-ins for VST3 hosts.\n",
        encoding="utf-8", newline="\n",
    )
    with (control_root / "md5sums").open("w", encoding="utf-8", newline="\n") as checks:
        for file in sorted(files_beneath(tree)):
            with file.open("rb") as stream:
                md5 = hashlib.file_digest(stream, "md5").hexdigest()
            checks.write(f"{md5}  {file.relative_to(tree).as_posix()}\n")
    with destination.open("wb") as target:
        target.write(b"!<arch>\n")
        ar_member(target, "debian-binary", b"2.0\n")
        for name, root in (("control", control_root), ("data", tree)):
            compressed = io.BytesIO()
            with lzma.LZMAFile(compressed, "w", preset=3) as stream:
                make_tar(root, stream, tarfile.GNU_FORMAT)
            ar_member(target, name + ".tar.xz", compressed.getvalue())


def copy_docs(source, destination):
    for name in DOCS:
        destination.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(source / name, destination / name)
    for folder in ("Licenses", "Manual", "PDF", "Quickstart", "ParameterReference", "Screenshots"):
        shutil.copytree(source / folder, destination / folder)
    for name in ("RELEASE_NOTES-DE.md", "RELEASE_NOTES-EN.md"):
        shutil.copyfile(source / name, destination / name)


def stage_portable(root, bundles, docs):
    target = root / "VSTi-FX"
    shutil.copytree(bundles, target)
    copy_docs(docs, target / "Documentation")
    write_manifest(target / "Documentation/SHA256SUMS.txt", root, files_beneath(root))


def make_nsis(arguments, windows_tree, plugins, output):
    nsis_stage = windows_tree.parent / "nsis"
    nsis_stage.mkdir()
    shutil.copytree(windows_tree / "VSTi-FX", nsis_stage, dirs_exist_ok=True,
                    ignore=shutil.ignore_patterns("*.vst3"))
    shutil.copytree(arguments.windows, nsis_stage / "bundles")
    docs = nsis_stage / "Documentation"
    checksums = docs / "SHA256SUMS.txt"
    checksums.unlink()
    write_manifest(checksums, docs, files_beneath(docs))
    manifest = {p.relative_to(nsis_stage / "Documentation").as_posix(): sha(p)
                for p in files_beneath(nsis_stage / "Documentation")}
    previous = json.loads(arguments.previous_docs.read_bytes())
    (nsis_stage / "documentation.json").write_text(
        json.dumps({"Current": manifest, "Previous": previous}), encoding="utf-8"
    )
    shutil.copyfile(arguments.inputs, nsis_stage / "release-inputs.json")
    effects = nsis_stage / "effects.nsh"
    effects.write_text("".join(f'!insertmacro Effect Sec{i} "{p["name"].removeprefix("VSTi-FX ")}"\n'
                               for i, p in enumerate(plugins)), encoding="ascii")
    for mode in ("Setup", "Update"):
        destination = output / f"{RELEASE}-Windows-x64-{mode}.exe"
        prefix = "/" if arguments.nsis.suffix.lower() == ".exe" else "-"
        defines = {
            "PAYLOAD": nsis_stage, "ENGINE": HERE / "Windows-Migration.ps1",
            "JOURNAL": HERE / "Windows-Journal.ps1", "OUTPUT": destination, "EFFECTS": effects,
        }
        flags = [f"{prefix}D{k}={v}" for k, v in defines.items()]
        if mode == "Update":
            flags.append(f"{prefix}DUPDATE")
        log = subprocess.run([str(arguments.nsis), f"{prefix}WX", *flags, str(HERE / "VSTi-FX.nsi")],
                             stdout=subprocess.PIPE, stderr=subprocess.STDOUT, check=False)
        (arguments.output / f"NSIS-{mode}.log").write_bytes(log.stdout)
        require(log.returncode == 0, f"NSIS {mode} build failed. See NSIS-{mode}.log")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for option in ("windows", "linux", "inputs", "docs", "output", "nsis", "previous-docs"):
        parser.add_argument("--" + option, type=lambda s: Path(s).resolve(), required=True)
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    staging = args.output / "staging"
    staging.mkdir()
    plugins = json.loads(args.inputs.read_bytes())
    require(len(plugins) == 18, "Expected 18 plug-ins")
    require(sum(len(set(p["parameterIds"])) for p in plugins) == 315, "Expected 315 parameter IDs")
    require(sum(p["presets"] for p in plugins) == 53, "Expected 53 factory variants")
    verify_bundles(args.windows, plugins, "windows")
    needed, imports = verify_bundles(args.linux, plugins, "linux")
    (args.output / "Linux-DT_NEEDED.json").write_text(json.dumps(imports, indent=2), encoding="utf-8")

    portable_win = staging / "portable-win"
    portable_linux = staging / "portable-linux"
    stage_portable(portable_win, args.windows, args.docs)
    stage_portable(portable_linux, args.linux, args.docs)
    make_zip(portable_win, args.output / f"{RELEASE}-Windows-x64-Portable.zip")
    with (args.output / f"{RELEASE}-Linux-x86_64-Portable.tar.gz").open("wb") as file:
        with gzip.GzipFile(filename="", fileobj=file, mode="wb", mtime=0) as stream:
            make_tar(portable_linux, stream)

    deb = staging / "deb"
    shutil.copytree(args.linux, deb / "usr/lib/vst3/VSTi-FX")
    doc_dir = deb / "usr/share/doc" / DEB_NAME
    copy_docs(args.docs, doc_dir)
    shutil.copyfile(doc_dir / "LICENSE", doc_dir / "copyright")
    write_manifest(doc_dir / "SHA256SUMS.txt", deb, files_beneath(deb))
    package = args.output / f"{RELEASE}-Linux-x86_64.deb"
    make_deb(deb, staging / "deb-control", package, needed)
    shutil.copyfile(package, args.output / f"{RELEASE}-Linux-x86_64-Update.deb")
    make_nsis(args, portable_win, plugins, args.output)


if __name__ == "__main__":
    main()

