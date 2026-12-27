# Quickstart

**VSTi-FX 0.3.0 · EN**

## Contents

- [Windows initial installation](#step-1)
- [Ubuntu initial installation](#step-2)
- [Portable installation](#step-3)
- [Scanning in OpenDAW](#step-4)
- [Scanning in Mixcraft](#step-5)
- [Using your first effect](#first-effect)

<a id="step-1"></a>

## Windows initial installation

Save your projects and close all VST3 hosts. Run VSTi-FX-0.3.0-Windows-x64-Setup.exe, select English or German and acknowledge the host reminder. The default destination is C:\Program Files\Common Files\VST3\VSTi-FX. A custom destination must be a local directory named VSTi-FX. Select the plug-ins you need. All 18 are selected by default. You can open the manual on the finish page. Then reopen your host and rescan VST3.

<a id="step-2"></a>

## Ubuntu initial installation

Open a terminal in the download directory. Run sudo apt install ./VSTi-FX-0.3.0-Linux-x86_64.deb. Bundles are installed under /usr/lib/vst3/VSTi-FX/. HTML manuals and PDFs are under /usr/share/doc/vsti-fx/. Start the host under your normal account and rescan the VST3 path.

<a id="step-3"></a>

## Portable installation

On Windows, extract the ZIP into a VST3 path scanned by the host or add the extracted directory in a host that supports custom paths. On Ubuntu, create a directory such as ~/.vst3 and run tar -xzf VSTi-FX-0.3.0-Linux-x86_64-Portable.tar.gz -C ~/.vst3. Keep the complete directory for each .vst3 bundle. Keep one copy per class ID in the host's scan paths. Open Documentation in the extracted VSTi-FX directory.

<a id="step-4"></a>

## Scanning in OpenDAW

In OpenDAW 1.0.1 Final, open the VST3 browser and start scanning. Search the effects list for VSTi-FX. To check a plug-in, add it to an FX slot, open the editor and play a signal. If a plug-in is missing, check the scan path, version and duplicate class IDs. Test Ubuntu editors locally. Remote editor streaming from the Ubuntu worker is an open OpenDAW issue.

<a id="step-5"></a>

## Scanning in Mixcraft

In Mixcraft 10.6, open plug-in preferences and rescan VST3 effects. Mixcraft should discover bundles in the standard path automatically. Select the effect from a track's FX list and open its editor. If one is missing, also check whether Mixcraft disabled it or rejected it during an earlier scan.

<a id="first-effect"></a>

## Using your first effect

Add Equalizer to an FX slot. Start with Flat. Make a small cut with a bell band and compare with Bypass. Save the project. Use Export to keep a separate preset.

[User Manual](../Manual/EN/VSTi-FX-0.3.0-User-Manual-EN.html) · [Parameter Reference](../ParameterReference/VSTi-FX-0.3.0-Parameter-Reference-EN.html)
