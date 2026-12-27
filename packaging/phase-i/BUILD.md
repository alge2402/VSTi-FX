# VSTi-FX 0.3.0 build and packaging

Use CMake 3.28 or newer, Ninja, a C++20 compiler and Python 3.11 or newer for packaging.

## Corresponding source build

The release source archive contains `vendor/juce`, selected from the exact pinned JUCE 8.0.16 archive. Pass its absolute path as `FETCHCONTENT_SOURCE_DIR_JUCE`. The selection includes CMake/juceaide and the JUCE module source; the example tree, example media, alternate SDKs for AAX and ASIO and optional extras were omitted. The original CMake file also accepts a full upstream archive with the recorded SHA-256 through `VSTIFX_JUCE_ARCHIVE`.

- Windows 11 x64. Start the x64 Native Tools prompt for Visual Studio Insiders. Use presets `windows-x64` and `windows-x64-debug`.
- Ubuntu 24.04 x86-64. Install `build-essential cmake ninja-build pkg-config clang libasound2-dev libfreetype-dev libfontconfig1-dev libx11-dev libxext-dev libxinerama-dev libxrandr-dev libxcursor-dev libxcomposite-dev libxrender-dev libgl1-mesa-dev libglu1-mesa-dev` and use presets `linux-gcc`, `linux-gcc-debug`, `linux-clang` and `linux-clang-debug`.

For each preset use `cmake --preset <preset> -DFETCHCONTENT_SOURCE_DIR_JUCE=<absolute-juce-path>`, `cmake --build --preset <preset>`, then `ctest --preset <preset>`. Keep the audio suite tests hand-run and time-bounded when working in DAWs. Linux GCC Release and Windows MSVC Release are the distributable configurations. The Windows binaries use the host OS and the installed x64 Visual C++ runtime.

## Packaging

Run python packaging/phase-i/package.py --help for the package command. Supply the included release-inputs.json as --inputs and previous-docs.json as --previous-docs. The latter is the exact documentation inventory extracted from the earlier NSIS installer. Pass the included Documentation directory as --docs. Supply a directory of 18 Windows bundles and one of 18 Linux bundles. The separate release input JSON records the identities and exact input SHA-256 values. When packaging a fresh build, independently qualify its bytes and record the revised manifest first. NSIS 3.12 is needed to compile the Windows packages. Copy the NSIS COPYING file into the assembled documentation license directory and pass that directory to the package command.

The Linux DEB uses package revision 0.3.0-2 and one dpkg package for installation and update. The VST3 product version is 0.3.0. The two requested delivery names hold identical bytes. The Portable archives carry a payload manifest. The external SHA-256 manifest covers the packages themselves. The manifests deliberately omit their own checksum.


## Windows transaction recovery

The bundle engine checks the selected payload, the recognized original files and the backup inventories before moving files. Backups and migration journals are under %ProgramFiles%\VSTi-FX\Backups. Schema 2 journals record the ordered plan, completed move count, in-flight move and registration status. With hosts closed, rerun the installer with the same destination. It restores an interrupted file swap or completes registration after verifying a finished swap. Keep the journal and backups in place. Legacy journals and mismatched inventories require manual review.

NSIS Documentation/SHA256SUMS.txt uses paths relative to its installed Documentation directory. Bundle integrity is checked independently using the selected entries in release-inputs.json. The DEB manifest uses paths relative to the filesystem root. Portable manifests use paths relative to the extraction root.
