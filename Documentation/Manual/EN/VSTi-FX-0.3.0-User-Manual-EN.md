# User Manual

**VSTi-FX 0.3.0 · EN**

## Contents

- [01 · Introduction](#chapter-1)
- [02 · System requirements](#chapter-2)
- [03 · Windows initial installation](#chapter-3)
- [04 · Windows update](#chapter-4)
- [05 · Ubuntu initial installation](#chapter-5)
- [06 · Ubuntu update](#chapter-6)
- [07 · Portable installation](#chapter-7)
- [08 · Scanning in OpenDAW](#chapter-8)
- [09 · Scanning in Mixcraft](#chapter-9)
- [10 · Editor controls](#chapter-10)
- [11 · Factory presets](#chapter-11)
- [12 · User presets](#chapter-12)
- [13 · Parameter automation](#chapter-13)
- [14 · State and project compatibility](#chapter-14)
- [15 · Mono and stereo processing](#chapter-15)
- [16 · Sidechain and tempo sync](#chapter-16)
- [17 · Multicore DSP and real-time processing](#chapter-17)
- [18 · The 18 effects](#chapter-18)
- [01 · Equalizer](#fx-equalizer)
- [02 · Compressor](#fx-compressor)
- [03 · Limiter](#fx-limiter)
- [04 · Ducking](#fx-ducking)
- [05 · Reverb](#fx-reverb)
- [06 · Delay](#fx-delay)
- [07 · Multiband](#fx-multiband)
- [08 · Saturation](#fx-saturation)
- [09 · Gate](#fx-gate)
- [10 · Stereo](#fx-stereo)
- [11 · Chorus](#fx-chorus)
- [12 · Transient](#fx-transient)
- [13 · Filter](#fx-filter)
- [14 · DeEsser](#fx-deesser)
- [15 · Pitch](#fx-pitch)
- [16 · Meter](#fx-meter)
- [17 · Oscilloscope](#fx-oscilloscope)
- [18 · Spectrum](#fx-spectrum)
- [19 · Typical effect chains](#chapter-19)
- [20 · Troubleshooting](#chapter-20)
- [21 · Known limitations](#chapter-21)
- [22 · Uninstalling and rolling back](#chapter-22)
- [23 · Version history](#chapter-23)
- [24 · Licenses](#chapter-24)

<a id="chapter-1"></a>

## 01 · Introduction

VSTi-FX 0.3.0 includes 15 audio effects and three analyzers in VST3 format. Add an effect as an insert on a track or bus. Place Meter, Oscilloscope and Spectrum before or after processing to inspect the signal. The editor displays the product version, which is the same on Windows and Ubuntu.

<a id="chapter-2"></a>

## 02 · System requirements

Use an x64 VST3 host on Windows 11 x64 or Ubuntu 24.04 x86-64. OpenDAW 1.0.1 Final is the reference host. Mixcraft 10.6 was tested in use on Windows. Windows requires the x64 Visual C++ runtime. APT resolves Linux runtime dependencies. The Linux portable edition requires the same libraries to be available. If an editor fails on Linux, first check it in a local X11 session.

<a id="chapter-3"></a>

## 03 · Windows initial installation

Save your projects and close all VST3 hosts. Run VSTi-FX-0.3.0-Windows-x64-Setup.exe, select English or German and acknowledge the host reminder. The default destination is C:\Program Files\Common Files\VST3\VSTi-FX. A custom destination must be a local directory named VSTi-FX. Select the plug-ins you need. All 18 are selected by default. You can open the manual on the finish page. Then reopen your host and rescan VST3.

<a id="chapter-4"></a>

## 04 · Windows update

Run VSTi-FX-0.3.0-Windows-x64-Update.exe with the host closed. Back up projects, exported presets and earlier installation media. Review the list of detected older and duplicate bundles before confirming migration. Remove registered historical MSI versions through Installed apps first. Unrecognized bundles with matching names or class IDs stop the update. Check each account's VST3 paths on multi-user systems. After a process interruption, restart the installer with the same destination. Keep the open journal and its backups in place until recovery completes.

<a id="chapter-5"></a>

## 05 · Ubuntu initial installation

Open a terminal in the download directory. Run sudo apt install ./VSTi-FX-0.3.0-Linux-x86_64.deb. Bundles are installed under /usr/lib/vst3/VSTi-FX/. HTML manuals and PDFs are under /usr/share/doc/vsti-fx/. Start the host under your normal account and rescan the VST3 path.

<a id="chapter-6"></a>

## 06 · Ubuntu update

Close the host and run sudo apt install ./VSTi-FX-0.3.0-Linux-x86_64-Update.deb. Both DEB files contain the same vsti-fx package at revision 0.3.0-2. Plug-in version remains 0.3.0. Check it in the editor after scanning. Run dpkg-query -W vsti-fx to see the package revision. To reinstall the same revision, use apt install --reinstall with the local file.

<a id="chapter-7"></a>

## 07 · Portable installation

On Windows, extract the ZIP into a VST3 path scanned by the host or add the extracted directory in a host that supports custom paths. On Ubuntu, create a directory such as ~/.vst3 and run tar -xzf VSTi-FX-0.3.0-Linux-x86_64-Portable.tar.gz -C ~/.vst3. Keep the complete directory for each .vst3 bundle. Keep one copy per class ID in the host's scan paths. Open Documentation in the extracted VSTi-FX directory.

<a id="chapter-8"></a>

## 08 · Scanning in OpenDAW

In OpenDAW 1.0.1 Final, open the VST3 browser and start scanning. Search the effects list for VSTi-FX. To check a plug-in, add it to an FX slot, open the editor and play a signal. If a plug-in is missing, check the scan path, version and duplicate class IDs. Test Ubuntu editors locally. Remote editor streaming from the Ubuntu worker is an open OpenDAW issue.

<a id="chapter-9"></a>

## 09 · Scanning in Mixcraft

In Mixcraft 10.6, open plug-in preferences and rescan VST3 effects. Mixcraft should discover bundles in the standard path automatically. Select the effect from a track's FX list and open its editor. If one is missing, also check whether Mixcraft disabled it or rejected it during an earlier scan.

<a id="chapter-10"></a>

## 10 · Editor controls

Knobs change continuous values, switches toggle states, and menus select discrete options. Numeric fields show physical values. Many editors offer Undo, Redo, a preset bar and a resize handle at bottom right. Scroll when a parameter list extends beyond the panel. Compare processing with Bypass at similar output levels. Both references retain the English labels used by the editors.

<a id="chapter-11"></a>

## 11 · Factory presets

Open Presets and choose a variation by name or category. Find preset filters the list. Factory variations are built into the plug-ins. Ducking offers three additional Factory curves that replace the envelope only. Meter has no preset browser. The effect chapters list all 53 variations, including the three curves.

<a id="chapter-12"></a>

## 12 · User presets

Export writes the current state to a .vstifx file. Import loads a valid file for the same effect. Files in the plug-in's user folder appear under User. The folder is inside JUCE's user application-data location under VSTi-FX/Presets/VSTi-FX &lt;Effect&gt;. A / B switches between two temporary comparison states. Use Export to keep a persistent copy of your settings.

<a id="chapter-13"></a>

## 13 · Parameter automation

Enable automation for the FX slot in the host. Choose a parameter by its displayed name, draw or write the automation and play back the passage to check it. Discrete parameters switch among their listed choices. The VST3 ID identifies a parameter within its plug-in class. The tables show the automation flag. Ducking's endpoint time and curvature controls are excluded from host automation.

<a id="chapter-14"></a>

## 14 · State and project compatibility

The host stores plug-in state with the project. .vstifx files let you transfer settings for the same effect separately. Current and previously verified legacy states use the same parameter schema. When changing platforms, the host may need to relink by class ID if the project stores a module path. Open a copy of the old project, check slots and automation, then save in the destination host.

<a id="chapter-15"></a>

## 15 · Mono and stereo processing

All 18 plug-ins support a mono or stereo main bus with matching input and output layouts. Stereo-specific controls such as width, L/R routing and ping-pong require a stereo path to produce a spatial effect. Check correlation and the mono sum when changing the stereo image.

<a id="chapter-16"></a>

## 16 · Sidechain and tempo sync

Compressor, Ducking, Gate and Multiband have an optional mono or stereo auxiliary input. When the host routes a key signal to it, choose External or the Audio mode as appropriate. Separate aux routing in OpenDAW 1.0.1 Final remains unverified. Use Host Sync there for rhythmic ducking. Chorus, Delay and Filter derive synchronized timing from host tempo, with a 120 BPM fallback. Ducking Host Sync and the Gate pattern also use transport data when available. Ducking MIDI mode requires note events from the host.

<a id="chapter-17"></a>

## 17 · Multicore DSP and real-time processing

The plug-ins run in the host's audio callbacks. The host schedules its tracks and effect chains across cores. Smaller buffers give each callback less time. If you hear dropouts, increase the audio buffer, reduce concurrent processing or freeze tracks using the host. Pitch quality, oversampling and long chains affect load. A successful offline export verifies the mix in that mode. Real-time and cluster checks have separate load limits.

<a id="chapter-18"></a>

## 18 · The 18 effects

Each chapter includes signal flow, controls, uses, limitations, factory variations and the full parameter list. The three analyzers pass through the audio and display measurements.

<a id="fx-equalizer"></a>

## 01 · Equalizer

Eight parametric bands and two cut filters shape the response. Input → cut filters and bands → output trim. Select Low Cut, High Cut or a numbered band. Drag a band node or use Frequency, Gain and Q below the graph. Use a narrow bell to tame a resonance and check Auto Gain after spectral changes. Mid/side and independent L/R routing require stereo. The effective cutoff depends on sample rate.

![VSTi-FX Equalizer 0.3.0 · Original editor from Windows QA](../../Screenshots/Equalizer.png)

**Main bus** · Mono or stereo with matching input and output layouts.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · Flat (Mixing), Mix Cleanup (Mixing), Side Air (Stereo).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Output<br/><code>output_db</code> · 28191868 | -24 – 24 dB | 0 | Yes | – |
| Auto Gain<br/><code>auto_gain</code> · 1660902415 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Low Cut On<br/><code>low_cut_on</code> · 1935303751 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Low Cut Frequency<br/><code>low_cut_hz</code> · 1935303546 | 20 – 20000 Hz | 35 | Yes | – |
| Low Cut Slope<br/><code>low_cut_slope</code> · 1144292931 | 0 – 3 dB/oct | 0 (12) | Yes | 12 · 24 · 36 · 48 |
| High Cut On<br/><code>high_cut_on</code> · 1527879225 | 0 – 1 | 0 (Off) | Yes | Off · On |
| High Cut Frequency<br/><code>high_cut_hz</code> · 1527879020 | 20 – 20000 Hz | 18000 | Yes | – |
| High Cut Slope<br/><code>high_cut_slope</code> · 1137817361 | 0 – 3 dB/oct | 0 (12) | Yes | 12 · 24 · 36 · 48 |
| Band 1 On<br/><code>band1_on</code> · 280861794 | 0 – 1 | 1 (On) | Yes | Off · On |
| Band 1 Type<br/><code>band1_type</code> · 1472891133 | 0 – 3 | 0 (Bell) | Yes | Bell · Low Shelf · High Shelf · Notch |
| Band 1 Frequency<br/><code>band1_hz</code> · 280861589 | 20 – 20000 Hz | 60 | Yes | – |
| Band 1 Gain<br/><code>band1_db</code> · 280861441 | -18 – 18 dB | 0 | Yes | – |
| Band 1 Q<br/><code>band1_q</code> · 1810175374 | 0.15 – 18 | 0.7071068 | Yes | – |
| Band 1 Channel<br/><code>band1_route</code> · 560328934 | 0 – 4 | 0 (Stereo) | Yes | Stereo · Left · Right · Mid · Side |
| Band 2 On<br/><code>band2_on</code> · 280891585 | 0 – 1 | 1 (On) | Yes | Off · On |
| Band 2 Type<br/><code>band2_type</code> · 1501520284 | 0 – 3 | 0 (Bell) | Yes | Bell · Low Shelf · High Shelf · Notch |
| Band 2 Frequency<br/><code>band2_hz</code> · 280891380 | 20 – 20000 Hz | 120 | Yes | – |
| Band 2 Gain<br/><code>band2_db</code> · 280891232 | -18 – 18 dB | 0 | Yes | – |
| Band 2 Q<br/><code>band2_q</code> · 1810176335 | 0.15 – 18 | 0.7071068 | Yes | – |
| Band 2 Channel<br/><code>band2_route</code> · 1447832615 | 0 – 4 | 0 (Stereo) | Yes | Stereo · Left · Right · Mid · Side |
| Band 3 On<br/><code>band3_on</code> · 280921376 | 0 – 1 | 1 (On) | Yes | Off · On |
| Band 3 Type<br/><code>band3_type</code> · 1530149435 | 0 – 3 | 0 (Bell) | Yes | Bell · Low Shelf · High Shelf · Notch |
| Band 3 Frequency<br/><code>band3_hz</code> · 280921171 | 20 – 20000 Hz | 250 | Yes | – |
| Band 3 Gain<br/><code>band3_db</code> · 280921023 | -18 – 18 dB | 0 | Yes | – |
| Band 3 Q<br/><code>band3_q</code> · 1810177296 | 0.15 – 18 | 0.7071068 | Yes | – |
| Band 3 Channel<br/><code>band3_route</code> · 187852648 | 0 – 4 | 0 (Stereo) | Yes | Stereo · Left · Right · Mid · Side |
| Band 4 On<br/><code>band4_on</code> · 280951167 | 0 – 1 | 1 (On) | Yes | Off · On |
| Band 4 Type<br/><code>band4_type</code> · 1558778586 | 0 – 3 | 0 (Bell) | Yes | Bell · Low Shelf · High Shelf · Notch |
| Band 4 Frequency<br/><code>band4_hz</code> · 280950962 | 20 – 20000 Hz | 500 | Yes | – |
| Band 4 Gain<br/><code>band4_db</code> · 280950814 | -18 – 18 dB | 0 | Yes | – |
| Band 4 Q<br/><code>band4_q</code> · 1810178257 | 0.15 – 18 | 0.7071068 | Yes | – |
| Band 4 Channel<br/><code>band4_route</code> · 1075356329 | 0 – 4 | 0 (Stereo) | Yes | Stereo · Left · Right · Mid · Side |
| Band 5 On<br/><code>band5_on</code> · 280980958 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Band 5 Type<br/><code>band5_type</code> · 1587407737 | 0 – 3 | 0 (Bell) | Yes | Bell · Low Shelf · High Shelf · Notch |
| Band 5 Frequency<br/><code>band5_hz</code> · 280980753 | 20 – 20000 Hz | 1000 | Yes | – |
| Band 5 Gain<br/><code>band5_db</code> · 280980605 | -18 – 18 dB | 0 | Yes | – |
| Band 5 Q<br/><code>band5_q</code> · 1810179218 | 0.15 – 18 | 0.7071068 | Yes | – |
| Band 5 Channel<br/><code>band5_route</code> · 1962860010 | 0 – 4 | 0 (Stereo) | Yes | Stereo · Left · Right · Mid · Side |
| Band 6 On<br/><code>band6_on</code> · 281010749 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Band 6 Type<br/><code>band6_type</code> · 1616036888 | 0 – 3 | 0 (Bell) | Yes | Bell · Low Shelf · High Shelf · Notch |
| Band 6 Frequency<br/><code>band6_hz</code> · 281010544 | 20 – 20000 Hz | 2500 | Yes | – |
| Band 6 Gain<br/><code>band6_db</code> · 281010396 | -18 – 18 dB | 0 | Yes | – |
| Band 6 Q<br/><code>band6_q</code> · 1810180179 | 0.15 – 18 | 0.7071068 | Yes | – |
| Band 6 Channel<br/><code>band6_route</code> · 702880043 | 0 – 4 | 0 (Stereo) | Yes | Stereo · Left · Right · Mid · Side |
| Band 7 On<br/><code>band7_on</code> · 281040540 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Band 7 Type<br/><code>band7_type</code> · 1644666039 | 0 – 3 | 0 (Bell) | Yes | Bell · Low Shelf · High Shelf · Notch |
| Band 7 Frequency<br/><code>band7_hz</code> · 281040335 | 20 – 20000 Hz | 6000 | Yes | – |
| Band 7 Gain<br/><code>band7_db</code> · 281040187 | -18 – 18 dB | 0 | Yes | – |
| Band 7 Q<br/><code>band7_q</code> · 1810181140 | 0.15 – 18 | 0.7071068 | Yes | – |
| Band 7 Channel<br/><code>band7_route</code> · 1590383724 | 0 – 4 | 0 (Stereo) | Yes | Stereo · Left · Right · Mid · Side |
| Band 8 On<br/><code>band8_on</code> · 281070331 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Band 8 Type<br/><code>band8_type</code> · 1673295190 | 0 – 3 | 0 (Bell) | Yes | Bell · Low Shelf · High Shelf · Notch |
| Band 8 Frequency<br/><code>band8_hz</code> · 281070126 | 20 – 20000 Hz | 12000 | Yes | – |
| Band 8 Gain<br/><code>band8_db</code> · 281069978 | -18 – 18 dB | 0 | Yes | – |
| Band 8 Q<br/><code>band8_q</code> · 1810182101 | 0.15 – 18 | 0.7071068 | Yes | – |
| Band 8 Channel<br/><code>band8_route</code> · 330403757 | 0 – 4 | 0 (Stereo) | Yes | Stereo · Left · Right · Mid · Side |

<a id="fx-compressor"></a>

## 02 · Compressor

The detector reads level from the input or optional sidechain. Detector → gain curve and timing → gain reduction → makeup and parallel mix. Set Threshold and Ratio, watch Gain Reduction and adjust Attack and Release. SC Listen auditions the filtered detector path. For drum punch, try a slower attack to let the initial transient through. Lookahead adds latency, and External requires active aux routing.

![VSTi-FX Compressor 0.3.0 · Original editor from Windows QA](../../Screenshots/Compressor.png)

**Main bus** · Mono or stereo with matching input and output layouts. Optional mono/stereo aux input.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · General Purpose (Mixing), Drum Punch (Dynamics), Vocal Control (Dynamics).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Threshold<br/><code>threshold_db</code> · 743813330 | -60 – 0 dB | -18 | Yes | – |
| Ratio<br/><code>ratio</code> · 108285963 | 1 – 30 :1 | 4 | Yes | – |
| Attack<br/><code>attack_ms</code> · 1668579069 | 0.1 – 150 ms | 10 | Yes | – |
| Release<br/><code>release_ms</code> · 630356190 | 10 – 1500 ms | 110 | Yes | – |
| Knee<br/><code>knee_db</code> · 1571715322 | 0 – 36 dB | 6 | Yes | – |
| Makeup<br/><code>makeup_db</code> · 1286510452 | -6 – 30 dB | 0 | Yes | – |
| Lookahead<br/><code>lookahead_ms</code> · 1044844675 | 0 – 20 ms | 2 | Yes | – |
| Parallel<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 100 | Yes | – |
| Stereo Link<br/><code>stereo_link_pct</code> · 864555907 | 0 – 100 % | 100 | Yes | – |
| SC Low Cut<br/><code>sc_hpf_hz</code> · 538201442 | 20 – 1600 Hz | 20 | Yes | – |
| SC High Cut<br/><code>sc_lpf_hz</code> · 652718046 | 120 – 20000 Hz | 20000 | Yes | – |
| Auto Release<br/><code>auto_release</code> · 1062833527 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Detector<br/><code>detector</code> · 1048254406 | 0 – 1 | 0 (Peak) | Yes | Peak · RMS |
| Topology<br/><code>topology</code> · 1196016239 | 0 – 1 | 0 (Feedforward) | Yes | Feedforward · Feedback |
| SC Source<br/><code>sc_source</code> · 852663530 | 0 – 1 | 0 (Internal) | Yes | Internal · External |
| SC Listen<br/><code>sc_listen</code> · 646660758 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-limiter"></a>

## 03 · Limiter

Input Gain → peak or true-peak detection with lookahead → gain reduction → ceiling. Choose Mode and set Ceiling and Input Gain. Watch reduction and true peak. Use the limiter to catch the last few peaks on a bus and verify with Meter. Lookahead adds latency. Higher oversampling increases CPU load.

![VSTi-FX Limiter 0.3.0 · Original editor from Windows QA](../../Screenshots/Limiter.png)

**Main bus** · Mono or stereo with matching input and output layouts.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · True Peak -1 dB (Mastering), Broadcast Headroom (Mastering), Sample Peak Safety (Mixing).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Ceiling<br/><code>ceiling_db</code> · 491661120 | -24 – 0 dB | -1 | Yes | – |
| Input Gain<br/><code>input_db</code> · 470715667 | -24 – 36 dB | 0 | Yes | – |
| Lookahead<br/><code>lookahead_ms</code> · 1044844675 | 0 – 20 ms | 5 | Yes | – |
| Release<br/><code>release_ms</code> · 630356190 | 10 – 1000 ms | 110 | Yes | – |
| Mode<br/><code>mode</code> · 3357091 | 0 – 1 | 1 (True Peak) | Yes | Sample Peak · True Peak |
| Oversampling<br/><code>oversampling</code> · 1420097723 | 0 – 2 | 1 (4x) | Yes | 2x · 4x · 8x |
| Auto Release<br/><code>auto_release</code> · 1062833527 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Stereo Link<br/><code>stereo_link_pct</code> · 864555907 | 0 – 100 % | 100 | Yes | – |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-ducking"></a>

## 04 · Ducking

Host transport, free timing, MIDI or an audio trigger drives an envelope. Trigger → curve → gain control → dry/wet blend. Set Mode, Division or Period. Drag curve nodes, select them with Page Up/Down or move them with the arrow keys; Shift adjusts curvature. Try Quarter Note Pump to make room for a kick in the bass track. MIDI/audio triggering depends on the host. Four endpoint parameters are excluded from automation.

![VSTi-FX Ducking 0.3.0 · Original editor from Windows QA](../../Screenshots/Ducking.png)

**Main bus** · Mono or stereo with matching input and output layouts. Optional mono/stereo aux input.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · Quarter Note Pump (EDM), Eighth Note Pulse (EDM), Free Swell (Sound Design), Deep Pump (Factory curves), Tight Kick (Factory curves), Gentle Pulse (Factory curves).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Mode<br/><code>mode</code> · 3357091 | 0 – 3 | 0 (Host Sync) | Yes | Host Sync · Free · MIDI · Audio |
| Division<br/><code>division</code> · 364720301 | 0 – 8 | 3 (1/4) | Yes | 1/32 · 1/16 · 1/8 · 1/4 · 1/2 · 1 Bar · 2 Bars · 4 Bars · 8 Bars |
| Note Form<br/><code>note_form</code> · 1780563185 | 0 – 2 | 0 (Straight) | Yes | Straight · Triplet · Dotted |
| Period<br/><code>period_ms</code> · 566597860 | 20 – 8000 ms | 500 | Yes | – |
| Phase<br/><code>phase_deg</code> · 1721796418 | 0 – 360 deg | 0 | Yes | – |
| Depth<br/><code>depth_pct</code> · 1462014309 | 0 – 100 % | 100 | Yes | – |
| Dry/Wet<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 100 | Yes | – |
| Attack<br/><code>attack_ms</code> · 1668579069 | 0.1 – 50 ms | 1 | Yes | – |
| Release<br/><code>release_ms</code> · 630356190 | 0.1 – 100 ms | 4 | Yes | – |
| Audio Trigger<br/><code>trigger_db</code> · 1363517541 | -60 – 0 dB | -24 | Yes | – |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Point 1 Time<br/><code>node1_time</code> · 219424413 | 0 – 1 | 0 | No | – |
| Point 1 Gain<br/><code>node1_gain</code> · 219029327 | 0 – 1 | 0.05 | Yes | – |
| Point 1 Curvature<br/><code>node1_shape</code> · 358741457 | -1 – 1 | 0 | Yes | – |
| Point 2 Time<br/><code>node2_time</code> · 248053564 | 0 – 1 | 0.06 | Yes | – |
| Point 2 Gain<br/><code>node2_gain</code> · 247658478 | 0 – 1 | 0.05 | Yes | – |
| Point 2 Curvature<br/><code>node2_shape</code> · 1246245138 | -1 – 1 | 0 | Yes | – |
| Point 3 Time<br/><code>node3_time</code> · 276682715 | 0 – 1 | 0.2 | Yes | – |
| Point 3 Gain<br/><code>node3_gain</code> · 276287629 | 0 – 1 | 0.26 | Yes | – |
| Point 3 Curvature<br/><code>node3_shape</code> · 2133748819 | -1 – 1 | 0.15 | Yes | – |
| Point 4 Time<br/><code>node4_time</code> · 305311866 | 0 – 1 | 0.38 | Yes | – |
| Point 4 Gain<br/><code>node4_gain</code> · 304916780 | 0 – 1 | 0.66 | Yes | – |
| Point 4 Curvature<br/><code>node4_shape</code> · 873768852 | -1 – 1 | -0.15 | Yes | – |
| Point 5 Time<br/><code>node5_time</code> · 333941017 | 0 – 1 | 0.54 | Yes | – |
| Point 5 Gain<br/><code>node5_gain</code> · 333545931 | 0 – 1 | 0.92 | Yes | – |
| Point 5 Curvature<br/><code>node5_shape</code> · 1761272533 | -1 – 1 | 0 | Yes | – |
| Point 6 Time<br/><code>node6_time</code> · 362570168 | 0 – 1 | 0.7 | Yes | – |
| Point 6 Gain<br/><code>node6_gain</code> · 362175082 | 0 – 1 | 1 | Yes | – |
| Point 6 Curvature<br/><code>node6_shape</code> · 501292566 | -1 – 1 | 0 | Yes | – |
| Point 7 Time<br/><code>node7_time</code> · 391199319 | 0 – 1 | 0.85 | Yes | – |
| Point 7 Gain<br/><code>node7_gain</code> · 390804233 | 0 – 1 | 1 | Yes | – |
| Point 7 Curvature<br/><code>node7_shape</code> · 1388796247 | -1 – 1 | 0 | Yes | – |
| Point 8 Time<br/><code>node8_time</code> · 419828470 | 0 – 1 | 1 | No | – |
| Point 8 Gain<br/><code>node8_gain</code> · 419433384 | 0 – 1 | 1 | Yes | – |
| Point 8 Curvature<br/><code>node8_shape</code> · 128816280 | -1 – 1 | 0 | No | – |

<a id="fx-reverb"></a>

## 05 · Reverb

The wet signal combines pre-delay, early reflections and a reverb network. Input → pre-delay → reflections and decay → tone shaping and dry/wet. Choose Algorithm and adjust Decay, Damping and width. Try some pre-delay on vocals to keep the direct sound clear. Freeze holds the tail. A mono path loses the stereo spatial effect.

![VSTi-FX Reverb 0.3.0 · Original editor from Windows QA](../../Screenshots/Reverb.png)

**Main bus** · Mono or stereo with matching input and output layouts.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · Warm Hall (Spaces), Small Drum Room (Spaces), Lead Plate (Spaces), Long Wash (Ambient).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Algorithm<br/><code>model</code> · 104069929 | 0 – 4 | 1 (Hall) | Yes | Room · Hall · Plate · Chamber · Ambient |
| Pre-Delay<br/><code>predelay_ms</code> · 476579205 | 0 – 250 ms | 22 | Yes | – |
| Decay<br/><code>decay_s</code> · 1542036782 | 0.1 – 35 s | 2.4 | Yes | – |
| Early Reflections<br/><code>early_pct</code> · 687443461 | 0 – 100 % | 25 | Yes | – |
| Diffusion<br/><code>diffusion_pct</code> · 1592705383 | 0 – 100 % | 70 | Yes | – |
| Damping<br/><code>damping_pct</code> · 1087130660 | 0 – 100 % | 45 | Yes | – |
| Low Cut<br/><code>low_cut_hz</code> · 1935303546 | 20 – 2000 Hz | 70 | Yes | – |
| High Cut<br/><code>high_cut_hz</code> · 1527879020 | 300 – 20000 Hz | 11500 | Yes | – |
| Modulation<br/><code>modulation_pct</code> · 1764640670 | 0 – 100 % | 28 | Yes | – |
| Stereo Width<br/><code>width_pct</code> · 2096282344 | 0 – 200 % | 100 | Yes | – |
| Dry/Wet<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 22 | Yes | – |
| Freeze<br/><code>freeze</code> · 881080983 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-delay"></a>

## 06 · Delay

The input feeds delay lines with filtering, modulation and feedback. Input → delay head → filters and feedback → repeat ducking and dry/wet. Choose Digital or Tape, set Time or Tempo Sync with Division and adjust Feedback. Try a dotted eighth on a lead. Alternating ping-pong repeats require stereo. Freeze holds existing echoes. Synchronized times are internally limited to 1–8,000 ms.

![VSTi-FX Delay 0.3.0 · Original editor from Windows QA](../../Screenshots/Delay.png)

**Main bus** · Mono or stereo with matching input and output layouts.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · Flat Stereo (Digital), Dotted Ping-Pong (Digital), Warm Slap (Tape).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Routing<br/><code>routing</code> · 1385652422 | 0 – 2 | 1 (Stereo) | Yes | Mono · Stereo · Ping-Pong |
| Model<br/><code>model</code> · 104069929 | 0 – 1 | 0 (Digital) | Yes | Digital · Tape |
| Tempo Sync<br/><code>sync</code> · 3545755 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Time<br/><code>time_ms</code> · 833556568 | 1 – 4000 ms | 375 | Yes | – |
| Division<br/><code>division</code> · 364720301 | 0 – 7 | 5 (1/4) | Yes | 1/32 · 1/16 · 1/8 Triplet · 1/8 · 1/8 Dotted · 1/4 · 1/2 · 1/1 |
| Time Spread<br/><code>spread_pct</code> · 1732108309 | -50 – 50 % | 0 | Yes | – |
| Feedback<br/><code>feedback_pct</code> · 422019367 | 0 – 96 % | 36 | Yes | – |
| Cross-Feedback<br/><code>cross_pct</code> · 1397708898 | 0 – 100 % | 0 | Yes | – |
| Low Cut<br/><code>low_cut_hz</code> · 1935303546 | 20 – 2000 Hz | 20 | Yes | – |
| High Cut<br/><code>high_cut_hz</code> · 1527879020 | 300 – 20000 Hz | 20000 | Yes | – |
| Modulation<br/><code>modulation_pct</code> · 1764640670 | 0 – 100 % | 0 | Yes | – |
| Mod Rate<br/><code>mod_rate_hz</code> · 52536468 | 0.05 – 5 Hz | 0.4 | Yes | – |
| Ducking<br/><code>ducking_db</code> · 833699828 | 0 – 24 dB | 0 | Yes | – |
| Dry/Wet<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 22 | Yes | – |
| Freeze<br/><code>freeze</code> · 881080983 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-multiband"></a>

## 07 · Multiband

Crossovers split the main signal into up to five bands. Input → split → per-band dynamics → sum. Choose Band Count and Crossovers and set Threshold, Ratio and timing for each band. Solo and Mute help identify each band. Control an uneven low end with modest reduction in the lowest band. The external detector requires aux routing. Band controls apply to the active band count.

![VSTi-FX Multiband 0.3.0 · Original editor from Windows QA](../../Screenshots/Multiband.png)

**Main bus** · Mono or stereo with matching input and output layouts. Optional mono/stereo aux input.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · Flat Split (Mixing), Bass Control (Mixing), Wideband Balance (Mixing).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Band Count<br/><code>bands</code> · 93503710 | 0 – 3 | 1 (3) | Yes | 2 · 3 · 4 · 5 |
| Crossover 1<br/><code>crossover_1_hz</code> · 1459996715 | 30 – 18000 Hz | 120 | Yes | – |
| Crossover 2<br/><code>crossover_2_hz</code> · 1460026506 | 30 – 18000 Hz | 420 | Yes | – |
| Crossover 3<br/><code>crossover_3_hz</code> · 1460056297 | 30 – 18000 Hz | 1900 | Yes | – |
| Crossover 4<br/><code>crossover_4_hz</code> · 1460086088 | 30 – 18000 Hz | 6200 | Yes | – |
| Stereo Link<br/><code>link_pct</code> · 1194525468 | 0 – 100 % | 100 | Yes | – |
| Detector Source<br/><code>source</code> · 1250977819 | 0 – 1 | 0 (Internal) | Yes | Internal · External |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Band 1 Threshold<br/><code>band1_threshold_db</code> · 1090598805 | -60 – 0 dB | -18 | Yes | – |
| Band 1 Ratio<br/><code>band1_ratio</code> · 559910568 | 1 – 20 :1 | 1 | Yes | – |
| Band 1 Attack<br/><code>band1_attack_ms</code> · 53815066 | 0.1 – 160 ms | 15 | Yes | – |
| Band 1 Release<br/><code>band1_release_ms</code> · 2112279649 | 8 – 1700 ms | 110 | Yes | – |
| Band 1 Makeup<br/><code>band1_makeup_db</code> · 1819230097 | -18 – 24 dB | 0 | Yes | – |
| Band 1 Expansion<br/><code>band1_expansion</code> · 550597852 | 1 – 6 :1 | 1 | Yes | – |
| Band 1 Solo<br/><code>band1_solo</code> · 1472851618 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Band 1 Mute<br/><code>band1_mute</code> · 1472678876 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Band 2 Threshold<br/><code>band2_threshold_db</code> · 585040180 | -60 – 0 dB | -18 | Yes | – |
| Band 2 Ratio<br/><code>band2_ratio</code> · 1447414249 | 1 – 20 :1 | 1 | Yes | – |
| Band 2 Attack<br/><code>band2_attack_ms</code> · 404347355 | 0.1 – 160 ms | 15 | Yes | – |
| Band 2 Release<br/><code>band2_release_ms</code> · 93878720 | 8 – 1700 ms | 110 | Yes | – |
| Band 2 Makeup<br/><code>band2_makeup_db</code> · 22278738 | -18 – 24 dB | 0 | Yes | – |
| Band 2 Expansion<br/><code>band2_expansion</code> · 901130141 | 1 – 6 :1 | 1 | Yes | – |
| Band 2 Solo<br/><code>band2_solo</code> · 1501480769 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Band 2 Mute<br/><code>band2_mute</code> · 1501308027 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Band 3 Threshold<br/><code>band3_threshold_db</code> · 79481555 | -60 – 0 dB | -18 | Yes | – |
| Band 3 Ratio<br/><code>band3_ratio</code> · 187434282 | 1 – 20 :1 | 1 | Yes | – |
| Band 3 Attack<br/><code>band3_attack_ms</code> · 754879644 | 0.1 – 160 ms | 15 | Yes | – |
| Band 3 Release<br/><code>band3_release_ms</code> · 222961439 | 8 – 1700 ms | 110 | Yes | – |
| Band 3 Makeup<br/><code>band3_makeup_db</code> · 372811027 | -18 – 24 dB | 0 | Yes | – |
| Band 3 Expansion<br/><code>band3_expansion</code> · 1251662430 | 1 – 6 :1 | 1 | Yes | – |
| Band 3 Solo<br/><code>band3_solo</code> · 1530109920 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Band 3 Mute<br/><code>band3_mute</code> · 1529937178 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Band 4 Threshold<br/><code>band4_threshold_db</code> · 1721406578 | -60 – 0 dB | -18 | Yes | – |
| Band 4 Ratio<br/><code>band4_ratio</code> · 1074937963 | 1 – 20 :1 | 1 | Yes | – |
| Band 4 Attack<br/><code>band4_attack_ms</code> · 1105411933 | 0.1 – 160 ms | 15 | Yes | – |
| Band 4 Release<br/><code>band4_release_ms</code> · 352044158 | 8 – 1700 ms | 110 | Yes | – |
| Band 4 Makeup<br/><code>band4_makeup_db</code> · 723343316 | -18 – 24 dB | 0 | Yes | – |
| Band 4 Expansion<br/><code>band4_expansion</code> · 1602194719 | 1 – 6 :1 | 1 | Yes | – |
| Band 4 Solo<br/><code>band4_solo</code> · 1558739071 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Band 4 Mute<br/><code>band4_mute</code> · 1558566329 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Band 5 Threshold<br/><code>band5_threshold_db</code> · 1215847953 | -60 – 0 dB | -18 | Yes | – |
| Band 5 Ratio<br/><code>band5_ratio</code> · 1962441644 | 1 – 20 :1 | 1 | Yes | – |
| Band 5 Attack<br/><code>band5_attack_ms</code> · 1455944222 | 0.1 – 160 ms | 15 | Yes | – |
| Band 5 Release<br/><code>band5_release_ms</code> · 481126877 | 8 – 1700 ms | 110 | Yes | – |
| Band 5 Makeup<br/><code>band5_makeup_db</code> · 1073875605 | -18 – 24 dB | 0 | Yes | – |
| Band 5 Expansion<br/><code>band5_expansion</code> · 1952727008 | 1 – 6 :1 | 1 | Yes | – |
| Band 5 Solo<br/><code>band5_solo</code> · 1587368222 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Band 5 Mute<br/><code>band5_mute</code> · 1587195480 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-saturation"></a>

## 08 · Saturation

Nonlinear curves generate harmonics. Input Gain → model with Drive, Bias and Tone → Output Gain and dry/wet. Choose a model, raise Drive and match levels when comparing against bypass. Blend in a little on bass to add presence. Higher oversampling costs CPU time. Use Auto Gain and level matching to compare.

![VSTi-FX Saturation 0.3.0 · Original editor from Windows QA](../../Screenshots/Saturation.png)

**Main bus** · Mono or stereo with matching input and output layouts.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · Tube Colour (Analog), Tape on Drums (Analog), Hard Peak Shaping (Clipping).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Model<br/><code>model</code> · 104069929 | 0 – 5 | 0 (Tube) | Yes | Tube · Tape · Transistor · Soft Clip · Hard Clip · Waveshape |
| Input Gain<br/><code>input_db</code> · 470715667 | -24 – 24 dB | 0 | Yes | – |
| Drive<br/><code>drive_db</code> · 1549202259 | -6 – 36 dB | 6 | Yes | – |
| Bias<br/><code>bias</code> · 3023545 | -0.6 – 0.6 | 0 | Yes | – |
| Tone<br/><code>tone_hz</code> · 1006254847 | 650 – 20000 Hz | 17500 | Yes | – |
| Output Gain<br/><code>output_db</code> · 28191868 | -24 – 24 dB | 0 | Yes | – |
| Dry/Wet<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 100 | Yes | – |
| Oversampling<br/><code>oversampling</code> · 1420097723 | 0 – 3 | 2 (4x) | Yes | Off · 2x · 4x · 8x |
| Auto Gain<br/><code>compensate</code> · 1414150455 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-gate"></a>

## 09 · Gate

An internal or external detector controls gating, expansion or the rhythmic pattern. Input or aux → detector → threshold and envelope → gain processing. Set Threshold, Hysteresis, Hold and Release to retain word endings or drum tails. In Pattern Gate mode, edit the step switches in the scrolling parameter list. External keying and transport-aligned patterns depend on host data.

![VSTi-FX Gate 0.3.0 · Original editor from Windows QA](../../Screenshots/Gate.png)

**Main bus** · Mono or stereo with matching input and output layouts. Optional mono/stereo aux input.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · Noise Gate (Dynamics), Floor Expander (Dynamics), Four on the Floor (Rhythm).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Mode<br/><code>mode</code> · 3357091 | 0 – 2 | 0 (Gate) | Yes | Gate · Expander · Rhythm |
| Threshold<br/><code>threshold_db</code> · 743813330 | -78 – 0 dB | -32 | Yes | – |
| Attack<br/><code>attack_ms</code> · 1668579069 | 0.1 – 150 ms | 1.5 | Yes | – |
| Hold<br/><code>hold_ms</code> · 1091752230 | 0 – 500 ms | 35 | Yes | – |
| Release<br/><code>release_ms</code> · 630356190 | 2 – 2000 ms | 90 | Yes | – |
| Hysteresis<br/><code>hysteresis_db</code> · 109784966 | 0 – 24 dB | 4 | Yes | – |
| Range<br/><code>range_db</code> · 252859072 | 0 – 90 dB | 60 | Yes | – |
| Expansion Ratio<br/><code>ratio</code> · 108285963 | 1 – 8 :1 | 2 | Yes | – |
| SC Low Cut<br/><code>sc_hpf_hz</code> · 538201442 | 20 – 2000 Hz | 20 | Yes | – |
| SC High Cut<br/><code>sc_lpf_hz</code> · 652718046 | 300 – 20000 Hz | 20000 | Yes | – |
| Detector Source<br/><code>source</code> · 1250977819 | 0 – 1 | 0 (Internal) | Yes | Internal · External |
| Pattern Length<br/><code>division</code> · 364720301 | 0 – 3 | 1 (1 Bar) | Yes | Half Bar · 1 Bar · 2 Bars · 4 Bars |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Step 1<br/><code>step1</code> · 109761253 | 0 – 1 | 1 (On) | Yes | Off · On |
| Step 2<br/><code>step2</code> · 109761254 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Step 3<br/><code>step3</code> · 109761255 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Step 4<br/><code>step4</code> · 109761256 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Step 5<br/><code>step5</code> · 109761257 | 0 – 1 | 1 (On) | Yes | Off · On |
| Step 6<br/><code>step6</code> · 109761258 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Step 7<br/><code>step7</code> · 109761259 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Step 8<br/><code>step8</code> · 109761260 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Step 9<br/><code>step9</code> · 109761261 | 0 – 1 | 1 (On) | Yes | Off · On |
| Step 10<br/><code>step10</code> · 1255115243 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Step 11<br/><code>step11</code> · 1255115244 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Step 12<br/><code>step12</code> · 1255115245 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Step 13<br/><code>step13</code> · 1255115246 | 0 – 1 | 1 (On) | Yes | Off · On |
| Step 14<br/><code>step14</code> · 1255115247 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Step 15<br/><code>step15</code> · 1255115248 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Step 16<br/><code>step16</code> · 1255115249 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-stereo"></a>

## 10 · Stereo

An L/R and mid/side matrix controls width, balance and polarity. Input → channel/matrix processing and optional Bass Mono → output and display. Set Width, check the display and use Monitor. For synth pads, compare widening against the mono sum. A mono main bus provides no independent side signal.

![VSTi-FX Stereo 0.3.0 · Original editor from Windows QA](../../Screenshots/Stereo.png)

**Main bus** · Mono or stereo with matching input and output layouts.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · Flat Stereo (Monitoring), Mono Check (Monitoring), Focused Low End (Mixing).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Width<br/><code>width_pct</code> · 2096282344 | 0 – 200 % | 100 | Yes | – |
| Balance<br/><code>balance_pct</code> · 1646952702 | -100 – 100 % | 0 | Yes | – |
| Mid Gain<br/><code>mid_db</code> · 1073137109 | -24 – 18 dB | 0 | Yes | – |
| Side Gain<br/><code>side_db</code> · 2085224550 | -24 – 18 dB | 0 | Yes | – |
| Bass Crossover<br/><code>bass_crossover_hz</code> · 1733917053 | 30 – 600 Hz | 125 | Yes | – |
| Monitor<br/><code>audit</code> · 93166555 | 0 – 2 | 0 (Stereo) | Yes | Stereo · Mono · Side |
| Bass Mono<br/><code>bass_mono</code> · 731668547 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Swap L/R<br/><code>swap</code> · 3543443 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Invert Left<br/><code>invert_left</code> · 916696784 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Invert Right<br/><code>invert_right</code> · 505973875 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-chorus"></a>

## 11 · Chorus

An LFO modulates the selected circuit, such as Chorus, Flanger, Phaser, Vibrato, Tremolo or Auto-Pan. Input → modulated circuit → feedback where active → blend. Choose Mode and LFO Shape, set Rate or Tempo Sync, then Depth. Start with slow chorus for a wide synth. Stereo Phase and Auto-Pan need stereo for their spatial effect.

![VSTi-FX Chorus 0.3.0 · Original editor from Windows QA](../../Screenshots/Chorus.png)

**Main bus** · Mono or stereo with matching input and output layouts.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · Wide Chorus (Modulation), Slow Tape Flange (Modulation), Quarter Note Pan (Rhythm).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Mode<br/><code>mode</code> · 3357091 | 0 – 6 | 0 (Chorus) | Yes | Chorus · Ensemble · Flanger · Phaser · Vibrato · Tremolo · Auto-Pan |
| LFO Shape<br/><code>wave</code> · 3642105 | 0 – 4 | 0 (Sine) | Yes | Sine · Triangle · Ramp Up · Ramp Down · Square |
| Rate<br/><code>rate_hz</code> · 983464145 | 0.03 – 20 Hz | 0.65 | Yes | – |
| Depth<br/><code>depth_pct</code> · 1462014309 | 0 – 100 % | 45 | Yes | – |
| Feedback<br/><code>feedback_pct</code> · 422019367 | -85 – 85 % | 0 | Yes | – |
| Stereo Phase<br/><code>phase_deg</code> · 1721796418 | 0 – 180 deg | 90 | Yes | – |
| Tempo Sync<br/><code>sync</code> · 3545755 | 0 – 1 | 0 (Off) | Yes | Off · On |
| LFO Period<br/><code>division</code> · 364720301 | 0 – 7 | 3 (1/4) | Yes | 1/16 · 1/8 · 1/8 Dotted · 1/4 · 1/4 Dotted · 1/2 · 1 Bar (4/4) · 2 Bars (4/4) |
| Mix<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 50 | Yes | – |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-transient"></a>

## 12 · Transient

Envelope analysis distinguishes fast attacks from slower sustain. Input → transient detection → attack/sustain gain → output and mix. Set Sensitivity and watch the activity display. Emphasize attack for a snare or reduce Sustain to shorten its tail. With Multiband enabled, Crossover sets the split.

![VSTi-FX Transient 0.3.0 · Original editor from Windows QA](../../Screenshots/Transient.png)

**Main bus** · Mono or stereo with matching input and output layouts.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · Neutral (Dynamics), Tight Kit (Drums), Soften Picks (Dynamics).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Attack<br/><code>attack_db</code> · 1668578773 | -18 – 18 dB | 0 | Yes | – |
| Sustain<br/><code>sustain_db</code> · 1312798746 | -18 – 18 dB | 0 | Yes | – |
| Sensitivity<br/><code>sensitivity_pct</code> · 1599248193 | 0 – 100 % | 60 | Yes | – |
| Multiband<br/><code>split</code> · 109648666 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Crossover<br/><code>crossover_hz</code> · 926659613 | 100 – 8000 Hz | 850 | Yes | – |
| Output<br/><code>output_db</code> · 28191868 | -18 – 12 dB | 0 | Yes | – |
| Mix<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 100 | Yes | – |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-filter"></a>

## 13 · Filter

The filter shapes the signal using selectable response, slope, resonance and LFO. Input → filter model and stages → effect blend. Select Mode, Model and Slope, set Cutoff and Resonance, then inspect the response. Automate cutoff or sync the LFO for a techno build. The small-signal response is a guide when Drive adds nonlinear shaping.

![VSTi-FX Filter 0.3.0 · Original editor from Windows QA](../../Screenshots/Filter.png)

**Main bus** · Mono or stereo with matching input and output layouts.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · Clean Low-Pass (Filters), Tempo Sweep (Modulation), Warm Envelope (Modulation).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Mode<br/><code>mode</code> · 3357091 | 0 – 4 | 0 (Low-Pass) | Yes | Low-Pass · High-Pass · Band-Pass · Notch · Comb |
| Model<br/><code>model</code> · 104069929 | 0 – 2 | 0 (Clean) | Yes | Clean · Warm · Driven |
| Slope<br/><code>stages</code> · 1254989109 | 0 – 3 | 0 (1 × 12 dB) | Yes | 1 × 12 dB · 2 × 12 dB · 3 × 12 dB · 4 × 12 dB |
| Cutoff<br/><code>cutoff_hz</code> · 199910052 | 20 – 20000 Hz | 1800 | Yes | – |
| Resonance<br/><code>q</code> · 113 | 0.25 – 9 | 0.7071068 | Yes | – |
| Drive<br/><code>drive_db</code> · 1549202259 | 0 – 24 dB | 0 | Yes | – |
| LFO Shape<br/><code>wave</code> · 3642105 | 0 – 4 | 0 (Sine) | Yes | Sine · Triangle · Ramp Up · Ramp Down · Square |
| LFO Rate<br/><code>rate_hz</code> · 983464145 | 0.03 – 20 Hz | 0.7 | Yes | – |
| Tempo Sync<br/><code>sync</code> · 3545755 | 0 – 1 | 0 (Off) | Yes | Off · On |
| LFO Period<br/><code>division</code> · 364720301 | 0 – 7 | 3 (1/4) | Yes | 1/16 · 1/8 · 1/8 Dotted · 1/4 · 1/4 Dotted · 1/2 · 1 Bar (4/4) · 2 Bars (4/4) |
| LFO Depth<br/><code>lfo_oct</code> · 91773974 | 0 – 4 oct | 0 | Yes | – |
| Envelope Depth<br/><code>env_oct</code> · 557197006 | -4 – 4 oct | 0 | Yes | – |
| Env Attack<br/><code>attack_ms</code> · 1668579069 | 0.3 – 250 ms | 5 | Yes | – |
| Env Release<br/><code>release_ms</code> · 630356190 | 4 – 2000 ms | 90 | Yes | – |
| Mix<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 100 | Yes | – |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-deesser"></a>

## 14 · DeEsser

A band detector estimates sibilant energy. Input → sibilance detector → split-band or wideband reduction → output. Adjust Band Low and Band High, audition with Listen and set Threshold and Range. Use Split Band to target vocal sibilance and check the result with Listen switched off. Effective reduction depends on selecting the right frequency band.

![VSTi-FX DeEsser 0.3.0 · Original editor from Windows QA](../../Screenshots/DeEsser.png)

**Main bus** · Mono or stereo with matching input and output layouts.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · Split Presence (Vocals), Adaptive Voice (Vocals), Fine Treble (Mixing).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Band Low<br/><code>low_hz</code> · 1050615261 | 1000 – 12500 Hz | 4500 | Yes | – |
| Band High<br/><code>high_hz</code> · 915478735 | 1800 – 20000 Hz | 10500 | Yes | – |
| Threshold<br/><code>threshold_db</code> · 743813330 | -65 – -2 dB | -29 | Yes | – |
| Range<br/><code>range_db</code> · 252859072 | 0 – 30 dB | 10 | Yes | – |
| Attack<br/><code>attack_ms</code> · 1668579069 | 0.15 – 35 ms | 1.5 | Yes | – |
| Release<br/><code>release_ms</code> · 630356190 | 5 – 550 ms | 65 | Yes | – |
| Processing<br/><code>mode</code> · 3357091 | 0 – 1 | 1 (Split Band) | Yes | Broadband · Split Band |
| Auto Sensitivity<br/><code>auto_sensitivity</code> · 1231834127 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Listen<br/><code>listen</code> · 1044975047 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-pitch"></a>

## 15 · Pitch

The detector estimates one fundamental. Input → pitch detection and scale/key target → spectral shifting and formant control → mix. Choose Scale and Key, set Correction and Retune Speed, then watch Detected and Target. Use it on one vocal or lead line. Polyphonic chords are unsuitable for single-fundamental correction. Quality and host offline mode affect latency or processing cost.

![VSTi-FX Pitch 0.3.0 · Original editor from Windows QA](../../Screenshots/Pitch.png)

**Main bus** · Mono or stereo with matching input and output layouts.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · Natural Chromatic (Vocals), Fast Correction (Vocals), Fifth Up (Creative).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Scale<br/><code>scale</code> · 109250890 | 0 – 4 | 0 (Chromatic) | Yes | Chromatic · Major · Natural Minor · Major Pentatonic · Minor Pentatonic |
| Key<br/><code>root</code> · 3506402 | 0 – 11 | 0 (C) | Yes | C · C# · D · D# · E · F · F# · G · G# · A · A# · B |
| Correction<br/><code>strength_pct</code> · 1801332707 | 0 – 100 % | 100 | Yes | – |
| Retune Speed<br/><code>retune_ms</code> · 1216836026 | 2 – 450 ms | 45 | Yes | – |
| Humanize<br/><code>humanize_pct</code> · 150933929 | 0 – 100 % | 25 | Yes | – |
| Pitch Shift<br/><code>shift_st</code> · 1622122302 | -12 – 12 st | 0 | Yes | – |
| Preserve Formants<br/><code>formants_pct</code> · 1836848722 | 0 – 100 % | 70 | Yes | – |
| Quality<br/><code>quality</code> · 651215103 | 0 – 2 | 0 (Host Auto) | No | Host Auto · Realtime · High Quality |
| Mix<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 100 | Yes | – |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-meter"></a>

## 16 · Meter

Audio passes through to the output. The analysis branch shows sample peak, true peak, RMS, loudness, LRA, correlation and clipping. Press Reset before a new measurement and play the full passage. Place Meter after the master limiter. Bypass pauses measurements. Meter has no factory preset browser.

![VSTi-FX Meter 0.3.0 · Original editor from Windows QA](../../Screenshots/Meter.png)

**Main bus** · Mono or stereo with matching input and output layouts.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · None.

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Reset<br/><code>reset</code> · 108404047 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-oscilloscope"></a>

## 17 · Oscilloscope

Audio passes through. An analysis branch plots samples over time and aligns the display to the trigger. Set Time Basis, choose Trigger Source and Trigger Edge, then adjust Display Gain. Inspect a kick or bass waveform and use Freeze to hold the view. Display gain leaves the audio level unchanged.

![VSTi-FX Oscilloscope 0.3.0 · Original editor from Windows QA](../../Screenshots/Oscilloscope.png)

**Main bus** · Mono or stereo with matching input and output layouts.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · Stereo Triggered (Monitoring), Mid Side Comparison (Monitoring).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Time Basis<br/><code>duration_ms</code> · 1669418033 | 0.5 – 500 ms | 20 | Yes | – |
| Channels<br/><code>channels</code> · 1432626128 | 0 – 4 | 0 (Stereo Overlay) | Yes | Stereo Overlay · Stereo Stacked · Mid / Side · Left · Right |
| Trigger<br/><code>trigger</code> · 1087591864 | 0 – 2 | 1 (Auto) | Yes | Free · Auto · Normal |
| Trigger Source<br/><code>trigger_source</code> · 361476226 | 0 – 2 | 0 (Left) | Yes | Left · Right · Mid |
| Trigger Edge<br/><code>trigger_edge</code> · 375366628 | 0 – 1 | 0 (Rising) | Yes | Rising · Falling |
| Trigger Level<br/><code>trigger_level</code> · 905456189 | -1 – 1 | 0 | Yes | – |
| Display Gain<br/><code>display_gain_db</code> · 899407553 | -18 – 30 dB | 0 | Yes | – |
| Freeze<br/><code>freeze</code> · 881080983 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-spectrum"></a>

## 18 · Spectrum

Audio passes through. The FFT produces a frequency plot with smoothing and optional peak hold. Choose FFT Size and Channels, then set Smoothing and Display Range. Compare bass and kick before and after EQ to check where their spectra overlap. Larger FFT sizes improve frequency resolution and respond more slowly to short events.

![VSTi-FX Spectrum 0.3.0 · Original editor from Windows QA](../../Screenshots/Spectrum.png)

**Main bus** · Mono or stereo with matching input and output layouts.

**Automation** · See Auto. below. Discrete choices are indexed from 0.

**Factory variations** · Stereo Spectrum (Monitoring), Mid Side Detail (Monitoring).

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| FFT Size<br/><code>fft_size</code> · 1121336748 | 0 – 4 | 2 (2048) | Yes | 512 · 1024 · 2048 · 4096 · 8192 |
| Channels<br/><code>channels</code> · 1432626128 | 0 – 2 | 0 (Left / Right) | Yes | Left / Right · Mid / Side · Mid |
| Smoothing<br/><code>smoothing_ms</code> · 1487745617 | 0 – 1500 ms | 140 | Yes | – |
| Peak Hold<br/><code>peak_hold</code> · 554037279 | 0 – 1 | 1 (On) | Yes | Off · On |
| Display Range<br/><code>range_db</code> · 252859072 | 24 – 132 dB | 90 | Yes | – |
| Top of Display<br/><code>top_db</code> · 1279439784 | -30 – 18 dBFS | 3 | Yes | – |

<a id="chapter-19"></a>

## 19 · Typical effect chains

Use these chains as starting points. Listen after each stage, compare with bypass and adapt the order and intensity to the material.

- Drums, techno and rock: Equalizer → Compressor → Transient → Saturation. Remove troublesome frequencies, catch peaks and shape attack and sustain. Use low drive on already dense material.
- Bass, house and EDM: Equalizer → Compressor → Saturation → Limiter. Clean up the low end, steady the level and add harmonics for small speakers when needed. Add Host Sync Ducking for rhythmic space where appropriate.
- Supersaw, trance and EDM: Equalizer → Chorus → Stereo → Reverb. Make room for the bass, modulate the synth, set the width and check the mono sum.
- Lead and pop: Equalizer → Compressor → Delay → Reverb. Start with a short reverb and a low delay mix. Use Tempo Sync for rhythmic repeats.
- Vocals: Gate → Equalizer → DeEsser → Compressor → Reverb. Set the gate to preserve word endings. Use Listen to audition the sibilant band. Use Pitch on a single sung line and check the key and latency.
- Master, mixing and mastering: Equalizer → Multiband → Limiter → Meter. Start with small adjustments, compare at matched levels and put Meter last to read loudness and true peak.

<a id="chapter-20"></a>

## 20 · Troubleshooting

- Missing plug-in: Check the VST3 search path, complete bundle, architecture and duplicates. Rescan after the installer has closed.
- No aux signal: Check host routing, bus activation, input selection and trigger level. For tempo-based ducking, switch to Host Sync if appropriate.
- Linux editor missing: First check a local X11 host, package dependencies and read permissions. Distinguish a local editor issue from a remote image issue.
- Dropouts: Check buffer size, CPU load, Pitch quality and oversampling. Isolate the effect in a short copy of the project.
- Windows update stops: Close hosts, check the destination, and preserve migration.json and steps.log under %ProgramFiles%\VSTi-FX\Backups. A hash mismatch or older journal requires manual review.

<a id="chapter-21"></a>

## 21 · Known limitations

Technical acceptance of large real-time, DSP-load and cluster cases is partial. Earlier tests recorded missed callback and worker deadlines. System DPI, isolated host scenarios and Mixcraft automation remain partially open. User acceptance confirms practical use within its tested scope. OpenDAW 1.0.1 Final can open editors locally on Ubuntu, while remote streaming from the Ubuntu worker to the Windows master displayed no image despite confirmed window sharing. The issue is tracked for OpenDAW 1.0.2.

<a id="chapter-22"></a>

## 22 · Uninstalling and rolling back

Windows: Close hosts and remove VSTi-FX from Installed apps. If a current installer run was interrupted, restart Setup or Update to check the journal. An unfinished file swap restores the verified original bundles. A verified file swap can finish registration. To deliberately downgrade, use archived installers or verified backups while avoiding duplicate bundles in VST3 search paths.

Ubuntu: Remove vsti-fx with sudo apt remove vsti-fx. To install an archived earlier revision, use sudo apt install --allow-downgrades ./FILE.deb. Remove portable copies by taking their bundles out of the scan path. Keep projects and user presets separately.

<a id="chapter-23"></a>

## 23 · Version history

0.1.0 is the historical baseline for compatibility and migration checks. 0.3.0 aligns the product version across all 18 plug-ins. The Phase K and L distribution includes bilingual documentation and fixes Windows installer language and journal recovery. The Debian package advances to revision 0.3.0-2.

<a id="chapter-24"></a>

## 24 · Licenses

VSTi-FX and JUCE 8.0.16 are distributed here under GNU AGPLv3. Steinberg VST3 SDK 3.8.0 is licensed under MIT. License texts, third-party notices and build instructions accompany the distribution and the corresponding source archive. See also the [GNU AGPLv3](https://www.gnu.org/licenses/agpl-3.0.html).
