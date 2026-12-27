# Parameter Reference

**VSTi-FX 0.3.0 · EN**

## Contents

- [Reading the tables](#legend)
- [Equalizer](#fx-equalizer)
- [Compressor](#fx-compressor)
- [Limiter](#fx-limiter)
- [Ducking](#fx-ducking)
- [Reverb](#fx-reverb)
- [Delay](#fx-delay)
- [Multiband](#fx-multiband)
- [Saturation](#fx-saturation)
- [Gate](#fx-gate)
- [Stereo](#fx-stereo)
- [Chorus](#fx-chorus)
- [Transient](#fx-transient)
- [Filter](#fx-filter)
- [DeEsser](#fx-deesser)
- [Pitch](#fx-pitch)
- [Meter](#fx-meter)
- [Oscilloscope](#fx-oscilloscope)
- [Spectrum](#fx-spectrum)

<a id="legend"></a>

## Reading the tables

315 parameters across 18 VST3 plug-ins. The source key appears above the numeric VST3 ID. Discrete entries show the index range and default index, with options listed in index order. A bare range has no physical unit. Host normalization is 0 to 1. Auto. is the automation flag. The CSV also records the scale and source description.

[CSV](Parameterreferenz.csv)

<a id="fx-equalizer"></a>

## Equalizer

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

## Compressor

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

## Limiter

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

## Ducking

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

## Reverb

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

## Delay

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

## Multiband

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

## Saturation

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

## Gate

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

## Stereo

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

## Chorus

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

## Transient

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

## Filter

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

## DeEsser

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

## Pitch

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

## Meter

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| Reset<br/><code>reset</code> · 108404047 | 0 – 1 | 0 (Off) | Yes | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Yes | Off · On |

<a id="fx-oscilloscope"></a>

## Oscilloscope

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

## Spectrum

| Parameter / IDs | Range / unit | Default | Auto. | Choices |
| --- | --- | --- | --- | --- |
| FFT Size<br/><code>fft_size</code> · 1121336748 | 0 – 4 | 2 (2048) | Yes | 512 · 1024 · 2048 · 4096 · 8192 |
| Channels<br/><code>channels</code> · 1432626128 | 0 – 2 | 0 (Left / Right) | Yes | Left / Right · Mid / Side · Mid |
| Smoothing<br/><code>smoothing_ms</code> · 1487745617 | 0 – 1500 ms | 140 | Yes | – |
| Peak Hold<br/><code>peak_hold</code> · 554037279 | 0 – 1 | 1 (On) | Yes | Off · On |
| Display Range<br/><code>range_db</code> · 252859072 | 24 – 132 dB | 90 | Yes | – |
| Top of Display<br/><code>top_db</code> · 1279439784 | -30 – 18 dBFS | 3 | Yes | – |
