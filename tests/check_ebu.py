"""Run the supported stereo PCM cases from EBU Tech 3341 and 3342, table 1."""

import json
import subprocess
import sys
import wave
import zipfile


INT = {(3341, n): -23.0 for n in (1, 3, 4, 5, 7, 8)}
INT[3341, 2] = -33.0
LRA = {(3342, n): value for n, value in enumerate((10, 5, 20, 15, 5, 15), 1)}
TP = {(3341, n): value for n, value in enumerate((-6, -6, -6, -6, 3, 0, 0, 0, 0), 15)}
AUTHENTIC = {
    (3341, 7): "seq-3341-7_seq-3342-5-24bit.wav",
    (3341, 8): "seq-3341-2011-8_seq-3342-6-24bit-v02.wav",
}
AUTHENTIC[3342, 5] = AUTHENTIC[3341, 7]
AUTHENTIC[3342, 6] = AUTHENTIC[3341, 8]


def read_result(archive, file_name, executable):
    with archive.open(file_name) as source, wave.open(source, "rb") as wav:
        arguments = [str(wav.getframerate()), str(wav.getnchannels()), str(wav.getsampwidth())]
        sound = wav.readframes(wav.getnframes())
    command = subprocess.run([executable, *arguments], input=sound, capture_output=True, check=True)
    return json.loads(command.stdout)


def verify(executable, test_archive):
    requirements = [
        ("I", INT, -0.1, 0.1),
        ("S", {(3341, 1): -23.0, (3341, 2): -33.0, (3341, 9): -23.0}, -0.1, 0.1),
        ("Max M", {(3341, 1): -23.0, (3341, 2): -33.0}, -0.1, 0.1),
        ("TP", TP, -0.4, 0.2),
        ("LRA", LRA, -1.0, 1.0),
    ]
    succeeded = True
    cache = {}
    with zipfile.ZipFile(test_archive) as archive:
        names = archive.namelist()
        for quantity, sequence, low, high in requirements:
            for case, reference in sequence.items():
                document, number = case
                filename = AUTHENTIC.get(case)
                if filename is None:
                    filename = next(name for name in names if name.startswith(f"seq-{document}-{number}-"))
                if filename not in cache:
                    cache[filename] = read_result(archive, filename, executable)
                measured = cache[filename][quantity]
                passed = low - 1e-9 <= measured - reference <= high + 1e-9
                succeeded &= passed
                status = "PASS" if passed else "FAIL"
                print(f"{status} {document}-{number:02d} {quantity:>3}  measured {measured:7.3f}  reference {reference:6.2f}")
    return succeeded


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("usage: check_ebu.py <reference reader> <EBU test ZIP>")
    sys.exit(0 if verify(sys.argv[1], sys.argv[2]) else 1)
