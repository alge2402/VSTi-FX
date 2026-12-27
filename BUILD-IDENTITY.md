# VSTi-FX 0.3.0 build identity

The release target is VST3 0.3.0. The Ubuntu Debian packages use revision 0.3.0-2. The six platform packages are byte-identical to the verified Phase K/L packages. The kernels, coefficients and binary resources were carried forward.

| Distribution | Recorded compiler or packager | Qualified input |
| --- | --- | --- |
| Windows x64 VST3 Release | MSVC 19.52, windows-x64 | Phase F.1 Windows Release set, 18 modules |
| Ubuntu x86_64 VST3 Release | GCC 13.3.0, linux-gcc | Phase F.1 Linux Release set, 18 modules |
| Windows Setup and Update | NSIS 3.12 | Phase K/L package |
| Ubuntu DEB and Portable | Phase K/L Python packager | Verified VST3 modules, docs, licenses |

- Windows module-set SHA-256: e0517ebe147dea435ffbb282905a5d741f05a925e3513bb60e5cc5082ad98e32
- Linux module-set SHA-256: 71e0d513ab27b09ae3e38d6fbb32dfa30611054b058d70c5dc573c3ddd5be3f1
- Qualified input inventory SHA-256: 8d4610c9e257d82133874070bb8a7f5cea485639161c6d23ff64fe9756f6cab5
- Phase K/L source archive SHA-256: 534a4d0e224f3a72bd1d00715310be3371935eb7cc7e57b500801186ec36c431
- JUCE 8.0.16, pinned at a74b024c188339fdfe07b73088e6f6961ff66709. Steinberg VST3 SDK 3.8.0.

The release commit contains the corresponding source from the verified archive plus the public packaging documentation and static project site. The precise commit and annotated tag are recorded alongside the release assets. See [build instructions](BUILD.md), [packaging source](packaging/phase-i/), and [license notices](THIRD_PARTY_NOTICES.md).
