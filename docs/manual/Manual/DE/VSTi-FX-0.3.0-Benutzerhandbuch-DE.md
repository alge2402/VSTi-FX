# Benutzerhandbuch

**VSTi-FX 0.3.0 · DE**

## Inhaltsverzeichnis

- [01 · Einführung](#chapter-1)
- [02 · Systemvoraussetzungen](#chapter-2)
- [03 · Windows-Erstinstallation](#chapter-3)
- [04 · Windows-Update](#chapter-4)
- [05 · Ubuntu-Erstinstallation](#chapter-5)
- [06 · Ubuntu-Update](#chapter-6)
- [07 · Portable-Installation](#chapter-7)
- [08 · Plugin-Scan in OpenDAW](#chapter-8)
- [09 · Plugin-Scan in Mixcraft](#chapter-9)
- [10 · Allgemeine Bedienung](#chapter-10)
- [11 · Factory-Presets](#chapter-11)
- [12 · Benutzer-Presets](#chapter-12)
- [13 · Parameterautomation](#chapter-13)
- [14 · State- und Projektkompatibilität](#chapter-14)
- [15 · Mono- und Stereo-Verarbeitung](#chapter-15)
- [16 · Sidechain und Tempo-Synchronisation](#chapter-16)
- [17 · Multicore-DSP und Echtzeitverarbeitung](#chapter-17)
- [18 · Die 18 Effekte](#chapter-18)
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
- [19 · Typische Effektketten](#chapter-19)
- [20 · Fehlerbehebung](#chapter-20)
- [21 · Bekannte Einschränkungen](#chapter-21)
- [22 · Deinstallation und Rollback](#chapter-22)
- [23 · Versionshistorie](#chapter-23)
- [24 · Lizenzinformationen](#chapter-24)

<a id="chapter-1"></a>

## 01 · Einführung

VSTi-FX 0.3.0 umfasst 15 Audioeffekte und drei Analyse-Plugins im VST3-Format. Setze einen Effekt als Insert auf einer Spur oder einem Bus ein. Meter, Oscilloscope und Spectrum kannst du zur Kontrolle vor oder nach einer Bearbeitung einsetzen. Die Produktversion erscheint im Editor und bleibt unter Windows und Ubuntu gleich.

<a id="chapter-2"></a>

## 02 · Systemvoraussetzungen

Verwende einen x64-VST3-Host unter Windows 11 x64 oder Ubuntu 24.04 x86-64. Referenzhost ist OpenDAW 1.0.1 Final. Mixcraft 10.6 wurde unter Windows praktisch erprobt. Windows benötigt die x64-Visual-C++-Laufzeit. APT löst die Linux-Laufzeitabhängigkeiten auf. Für die portable Linux-Ausgabe müssen dieselben Bibliotheken bereits verfügbar sein. Prüfe bei Editorproblemen unter Linux zuerst eine lokale X11-Sitzung.

<a id="chapter-3"></a>

## 03 · Windows-Erstinstallation

Speichere deine Projekte und schließe alle VST3-Hosts. Starte VSTi-FX-0.3.0-Windows-x64-Setup.exe, wähle Deutsch oder Englisch und bestätige den DAW-Hinweis. Das Standardziel ist C:\Program Files\Common Files\VST3\VSTi-FX. Ein eigenes Ziel muss ein lokaler Ordner namens VSTi-FX sein. Wähle die benötigten Plugins aus. Alle 18 sind vorausgewählt. Auf der Abschlussseite kannst du das Handbuch öffnen. Starte danach deinen Host und scanne VST3 neu.

<a id="chapter-4"></a>

## 04 · Windows-Update

Starte VSTi-FX-0.3.0-Windows-x64-Update.exe bei geschlossenem Host. Sichere Projekte, exportierte Presets und ältere Installationsmedien. Prüfe die Liste erkannter Altbundles und Duplikate, bevor du die Migration bestätigst. Registrierte historische MSI-Versionen zuerst über „Installierte Apps“ entfernen. Unbekannte Bundles mit passenden Namen oder Class-IDs werden gesperrt. Prüfe bei mehreren Konten die jeweiligen VST3-Pfade. Nach einem Prozessabbruch starte den Installer mit demselben Ziel erneut. Lass ein offenes Journal und die zugehörigen Sicherungen bis zur Klärung am ursprünglichen Ort.

<a id="chapter-5"></a>

## 05 · Ubuntu-Erstinstallation

Öffne im Downloadordner ein Terminal. Installiere mit sudo apt install ./VSTi-FX-0.3.0-Linux-x86_64.deb. Die Bundles liegen unter /usr/lib/vst3/VSTi-FX/. Die HTML- und PDF-Handbücher findest du unter /usr/share/doc/vsti-fx/. Starte den Host mit deinem normalen Konto und scanne den VST3-Pfad neu.

<a id="chapter-6"></a>

## 06 · Ubuntu-Update

Schließe den Host und führe sudo apt install ./VSTi-FX-0.3.0-Linux-x86_64-Update.deb aus. Beide DEB-Dateien enthalten dasselbe Paket vsti-fx in Revision 0.3.0-2. Die Plugin-Version bleibt 0.3.0. Prüfe sie nach dem Scan im Editor. Mit dpkg-query -W vsti-fx prüfst du die Paketrevision. Für eine erneute Installation derselben Revision verwende apt install --reinstall mit der lokalen Datei.

<a id="chapter-7"></a>

## 07 · Portable-Installation

Entpacke unter Windows das ZIP in einen vom Host gescannten VST3-Pfad oder füge den entpackten Ordner im Host hinzu, sofern er benutzerdefinierte Pfade unterstützt. Unter Ubuntu erstelle beispielsweise ~/.vst3 und entpacke mit tar -xzf VSTi-FX-0.3.0-Linux-x86_64-Portable.tar.gz -C ~/.vst3. Belasse jedes .vst3-Bundle als vollständiges Verzeichnis. Verwende pro Host nur eine Kopie je Class-ID. Öffne Documentation im entpackten VSTi-FX-Ordner.

<a id="chapter-8"></a>

## 08 · Plugin-Scan in OpenDAW

Öffne in OpenDAW 1.0.1 Final den VST3-Browser und starte den Scan. Suche in der Effektliste nach VSTi-FX. Füge zum Test ein Plugin in einen FX-Slot ein, öffne seinen Editor und spiele ein Signal ab. Fehlt ein Plugin, prüfe Suchpfad, Version und doppelte Class-IDs. Teste Ubuntu-Editoren lokal. Die Remote-Bildübertragung vom Ubuntu-Worker ist als OpenDAW-Befund offen.

<a id="chapter-9"></a>

## 09 · Plugin-Scan in Mixcraft

Öffne in Mixcraft 10.6 die Plugin-Einstellungen und lasse die VST3-Effekte erneut scannen. Mit dem Standardpfad sollte Mixcraft die Bundles automatisch erkennen. Wähle den gewünschten Effekt in der FX-Liste einer Spur aus und öffne den Editor. Prüfe bei einem fehlenden Effekt auch, ob Mixcraft ihn deaktiviert oder beim früheren Scan zurückgewiesen hat.

<a id="chapter-10"></a>

## 10 · Allgemeine Bedienung

Regler verändern kontinuierliche Werte, Schalter wechseln Zustände, Menüs wählen diskrete Optionen. Numerische Felder zeigen die physischen Werte. Viele Editoren bieten Undo und Redo, eine Presetleiste und eine Größenänderung am unteren rechten Rand. Scrolle bei längeren Parameterlisten. Vergleiche Bearbeitungen mit Bypass und bei ähnlicher Ausgangslautstärke. Die englischen GUI-Namen stehen auch in der deutschen Referenz.

<a id="chapter-11"></a>

## 11 · Factory-Presets

Öffne Presets und wähle eine Variante nach Name oder Kategorie. Find preset filtert die Liste. Factory-Varianten sind im Plugin integriert. Ducking bietet drei zusätzliche Factory curves, die nur die Hüllkurve ersetzen. Meter besitzt keinen Preset-Browser. Die Kapitel nennen alle 53 Varianten einschließlich der drei Kurven.

<a id="chapter-12"></a>

## 12 · Benutzer-Presets

Export speichert den Zustand als .vstifx-Datei. Import lädt eine gültige Datei desselben Effekts. Im Nutzerordner des Plugins abgelegte Dateien erscheinen unter User. Der Pfad liegt im JUCE-Benutzer-Anwendungsdatenordner unter VSTi-FX/Presets/VSTi-FX &lt;Effekt&gt;. A / B wechselt zwischen zwei temporären Vergleichszuständen. Sichere Presets zusätzlich über Export.

<a id="chapter-13"></a>

## 13 · Parameterautomation

Aktiviere im Host die Automation für den FX-Slot. Wähle den Parameter über seinen angezeigten Namen, zeichne oder schreibe die Kurve und spiele die Stelle zur Kontrolle ab. Diskrete Parameter wechseln zwischen den angebotenen Optionen. Die VST3-ID identifiziert einen Parameter innerhalb der zugehörigen Plugin-Klasse. Die Tabellen nennen die Automationsfreigabe. Bei Ducking bleiben die Zeit und Krümmung der beiden Endpunkte ohne Host-Automation.

<a id="chapter-14"></a>

## 14 · State- und Projektkompatibilität

Der Host speichert den Plugin-State im Projekt. .vstifx-Dateien machen Einstellungen desselben Effekts separat übertragbar. Aktuelle und geprüfte historische States nutzen dasselbe Parameterschema. Beim Plattformwechsel kann der Host wegen gespeicherter Modulpfade eine erneute Zuordnung anhand der Class-ID benötigen. Öffne alte Projekte zunächst als Kopie, prüfe Slots und Automation und speichere dann im Zielhost.

<a id="chapter-15"></a>

## 15 · Mono- und Stereo-Verarbeitung

Alle 18 Plugins unterstützen einen Mono- oder Stereo-Hauptbus mit übereinstimmenden Ein- und Ausgängen. Stereo-spezifische Regler wie Breite, L/R-Routing und Ping-Pong benötigen für den räumlichen Effekt einen Stereo-Pfad. Prüfe Korrelation und Monosumme, wenn du das Stereobild bearbeitest.

<a id="chapter-16"></a>

## 16 · Sidechain und Tempo-Synchronisation

Compressor, Ducking, Gate und Multiband besitzen einen optionalen Mono- oder Stereo-Aux-Eingang. Routet der Host ein geeignetes Signal dorthin, aktiviere External beziehungsweise den Audio-Modus. Separates Aux-Routing in OpenDAW 1.0.1 Final ist offen. Für rhythmisches Ducking verwende dort Host Sync. Chorus, Delay und Filter beziehen ihre synchronisierte Zeit vom Host-Tempo, mit 120 BPM als Ersatzwert. Ducking-Host-Sync und das Gate-Pattern nutzen zusätzlich Transportdaten, soweit der Host diese liefert. MIDI-Ducking benötigt vom Host gelieferte Notenereignisse.

<a id="chapter-17"></a>

## 17 · Multicore-DSP und Echtzeitverarbeitung

Die Plugins laufen auf den Audio-Callbacks des Hosts. Der Host bestimmt die Verteilung seiner Spur- und Effektketten. Kleine Puffer geben einem Callback weniger Zeit. Bei Aussetzern erhöhe den Audiopuffer, reduziere parallele Last oder friere bearbeitete Spuren mit Hostfunktionen ein. Pitch-Qualität, Oversampling und lange Ketten beeinflussen die Last. Ein erfolgreicher Offline-Export belegt die Berechnung des Mixes in diesem Modus. Echtzeit- und Clusterprüfungen haben eigene Lastgrenzen.

<a id="chapter-18"></a>

## 18 · Die 18 Effekte

Jedes Kapitel zeigt Signalfluss, Bedienung, Einsatz, Grenzen, Factory-Varianten und die vollständige Parameterliste. Die drei Analyse-Plugins leiten das Audiosignal durch und zeigen Messdaten an.

<a id="fx-equalizer"></a>

## 01 · Equalizer

Acht parametrische Bänder und zwei Cut-Filter formen den Frequenzgang. Eingang → Cut-Filter und Bänder → Output. Wähle Low Cut, High Cut oder eine Bandnummer. Ziehe einen Bandpunkt im Graphen oder ändere Frequency, Gain und Q unter dem Graphen. Korrigiere Resonanzen mit einem schmalen Bell-Band und prüfe Auto Gain nach spektralen Änderungen. Mid/Side und getrennte L/R-Routen setzen Stereo voraus. Die wirksame Grenzfrequenz hängt von der Sample-Rate ab.

![VSTi-FX Equalizer 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Equalizer.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Flat (Mixing), Mix Cleanup (Mixing), Side Air (Stereo).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Output<br/><code>output_db</code> · 28191868 | -24 – 24 dB | 0 | Ja | – |
| Auto Gain<br/><code>auto_gain</code> · 1660902415 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Low Cut On<br/><code>low_cut_on</code> · 1935303751 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Low Cut Frequency<br/><code>low_cut_hz</code> · 1935303546 | 20 – 20000 Hz | 35 | Ja | – |
| Low Cut Slope<br/><code>low_cut_slope</code> · 1144292931 | 0 – 3 dB/oct | 0 (12) | Ja | 12 · 24 · 36 · 48 |
| High Cut On<br/><code>high_cut_on</code> · 1527879225 | 0 – 1 | 0 (Off) | Ja | Off · On |
| High Cut Frequency<br/><code>high_cut_hz</code> · 1527879020 | 20 – 20000 Hz | 18000 | Ja | – |
| High Cut Slope<br/><code>high_cut_slope</code> · 1137817361 | 0 – 3 dB/oct | 0 (12) | Ja | 12 · 24 · 36 · 48 |
| Band 1 On<br/><code>band1_on</code> · 280861794 | 0 – 1 | 1 (On) | Ja | Off · On |
| Band 1 Type<br/><code>band1_type</code> · 1472891133 | 0 – 3 | 0 (Bell) | Ja | Bell · Low Shelf · High Shelf · Notch |
| Band 1 Frequency<br/><code>band1_hz</code> · 280861589 | 20 – 20000 Hz | 60 | Ja | – |
| Band 1 Gain<br/><code>band1_db</code> · 280861441 | -18 – 18 dB | 0 | Ja | – |
| Band 1 Q<br/><code>band1_q</code> · 1810175374 | 0.15 – 18 | 0.7071068 | Ja | – |
| Band 1 Channel<br/><code>band1_route</code> · 560328934 | 0 – 4 | 0 (Stereo) | Ja | Stereo · Left · Right · Mid · Side |
| Band 2 On<br/><code>band2_on</code> · 280891585 | 0 – 1 | 1 (On) | Ja | Off · On |
| Band 2 Type<br/><code>band2_type</code> · 1501520284 | 0 – 3 | 0 (Bell) | Ja | Bell · Low Shelf · High Shelf · Notch |
| Band 2 Frequency<br/><code>band2_hz</code> · 280891380 | 20 – 20000 Hz | 120 | Ja | – |
| Band 2 Gain<br/><code>band2_db</code> · 280891232 | -18 – 18 dB | 0 | Ja | – |
| Band 2 Q<br/><code>band2_q</code> · 1810176335 | 0.15 – 18 | 0.7071068 | Ja | – |
| Band 2 Channel<br/><code>band2_route</code> · 1447832615 | 0 – 4 | 0 (Stereo) | Ja | Stereo · Left · Right · Mid · Side |
| Band 3 On<br/><code>band3_on</code> · 280921376 | 0 – 1 | 1 (On) | Ja | Off · On |
| Band 3 Type<br/><code>band3_type</code> · 1530149435 | 0 – 3 | 0 (Bell) | Ja | Bell · Low Shelf · High Shelf · Notch |
| Band 3 Frequency<br/><code>band3_hz</code> · 280921171 | 20 – 20000 Hz | 250 | Ja | – |
| Band 3 Gain<br/><code>band3_db</code> · 280921023 | -18 – 18 dB | 0 | Ja | – |
| Band 3 Q<br/><code>band3_q</code> · 1810177296 | 0.15 – 18 | 0.7071068 | Ja | – |
| Band 3 Channel<br/><code>band3_route</code> · 187852648 | 0 – 4 | 0 (Stereo) | Ja | Stereo · Left · Right · Mid · Side |
| Band 4 On<br/><code>band4_on</code> · 280951167 | 0 – 1 | 1 (On) | Ja | Off · On |
| Band 4 Type<br/><code>band4_type</code> · 1558778586 | 0 – 3 | 0 (Bell) | Ja | Bell · Low Shelf · High Shelf · Notch |
| Band 4 Frequency<br/><code>band4_hz</code> · 280950962 | 20 – 20000 Hz | 500 | Ja | – |
| Band 4 Gain<br/><code>band4_db</code> · 280950814 | -18 – 18 dB | 0 | Ja | – |
| Band 4 Q<br/><code>band4_q</code> · 1810178257 | 0.15 – 18 | 0.7071068 | Ja | – |
| Band 4 Channel<br/><code>band4_route</code> · 1075356329 | 0 – 4 | 0 (Stereo) | Ja | Stereo · Left · Right · Mid · Side |
| Band 5 On<br/><code>band5_on</code> · 280980958 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Band 5 Type<br/><code>band5_type</code> · 1587407737 | 0 – 3 | 0 (Bell) | Ja | Bell · Low Shelf · High Shelf · Notch |
| Band 5 Frequency<br/><code>band5_hz</code> · 280980753 | 20 – 20000 Hz | 1000 | Ja | – |
| Band 5 Gain<br/><code>band5_db</code> · 280980605 | -18 – 18 dB | 0 | Ja | – |
| Band 5 Q<br/><code>band5_q</code> · 1810179218 | 0.15 – 18 | 0.7071068 | Ja | – |
| Band 5 Channel<br/><code>band5_route</code> · 1962860010 | 0 – 4 | 0 (Stereo) | Ja | Stereo · Left · Right · Mid · Side |
| Band 6 On<br/><code>band6_on</code> · 281010749 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Band 6 Type<br/><code>band6_type</code> · 1616036888 | 0 – 3 | 0 (Bell) | Ja | Bell · Low Shelf · High Shelf · Notch |
| Band 6 Frequency<br/><code>band6_hz</code> · 281010544 | 20 – 20000 Hz | 2500 | Ja | – |
| Band 6 Gain<br/><code>band6_db</code> · 281010396 | -18 – 18 dB | 0 | Ja | – |
| Band 6 Q<br/><code>band6_q</code> · 1810180179 | 0.15 – 18 | 0.7071068 | Ja | – |
| Band 6 Channel<br/><code>band6_route</code> · 702880043 | 0 – 4 | 0 (Stereo) | Ja | Stereo · Left · Right · Mid · Side |
| Band 7 On<br/><code>band7_on</code> · 281040540 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Band 7 Type<br/><code>band7_type</code> · 1644666039 | 0 – 3 | 0 (Bell) | Ja | Bell · Low Shelf · High Shelf · Notch |
| Band 7 Frequency<br/><code>band7_hz</code> · 281040335 | 20 – 20000 Hz | 6000 | Ja | – |
| Band 7 Gain<br/><code>band7_db</code> · 281040187 | -18 – 18 dB | 0 | Ja | – |
| Band 7 Q<br/><code>band7_q</code> · 1810181140 | 0.15 – 18 | 0.7071068 | Ja | – |
| Band 7 Channel<br/><code>band7_route</code> · 1590383724 | 0 – 4 | 0 (Stereo) | Ja | Stereo · Left · Right · Mid · Side |
| Band 8 On<br/><code>band8_on</code> · 281070331 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Band 8 Type<br/><code>band8_type</code> · 1673295190 | 0 – 3 | 0 (Bell) | Ja | Bell · Low Shelf · High Shelf · Notch |
| Band 8 Frequency<br/><code>band8_hz</code> · 281070126 | 20 – 20000 Hz | 12000 | Ja | – |
| Band 8 Gain<br/><code>band8_db</code> · 281069978 | -18 – 18 dB | 0 | Ja | – |
| Band 8 Q<br/><code>band8_q</code> · 1810182101 | 0.15 – 18 | 0.7071068 | Ja | – |
| Band 8 Channel<br/><code>band8_route</code> · 330403757 | 0 – 4 | 0 (Stereo) | Ja | Stereo · Left · Right · Mid · Side |

<a id="fx-compressor"></a>

## 02 · Compressor

Der Detektor schätzt den Pegel aus dem Eingang oder dem optionalen Sidechain-Signal. Detektor → Kennlinie und Zeitglättung → Verstärkungsreduktion → Makeup und Parallel-Mix. Stelle Threshold und Ratio ein, beobachte Gain Reduction und passe Attack und Release an. SC Listen macht den gefilterten Detektorpfad hörbar. Für Drum-Punch lasse die erste Transiente mit längerer Attack passieren. Lookahead verursacht Latenz, und External benötigt aktives Aux-Routing.

![VSTi-FX Compressor 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Compressor.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen. Optionaler Mono-/Stereo-Aux-Eingang.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · General Purpose (Mixing), Drum Punch (Dynamics), Vocal Control (Dynamics).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Threshold<br/><code>threshold_db</code> · 743813330 | -60 – 0 dB | -18 | Ja | – |
| Ratio<br/><code>ratio</code> · 108285963 | 1 – 30 :1 | 4 | Ja | – |
| Attack<br/><code>attack_ms</code> · 1668579069 | 0.1 – 150 ms | 10 | Ja | – |
| Release<br/><code>release_ms</code> · 630356190 | 10 – 1500 ms | 110 | Ja | – |
| Knee<br/><code>knee_db</code> · 1571715322 | 0 – 36 dB | 6 | Ja | – |
| Makeup<br/><code>makeup_db</code> · 1286510452 | -6 – 30 dB | 0 | Ja | – |
| Lookahead<br/><code>lookahead_ms</code> · 1044844675 | 0 – 20 ms | 2 | Ja | – |
| Parallel<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 100 | Ja | – |
| Stereo Link<br/><code>stereo_link_pct</code> · 864555907 | 0 – 100 % | 100 | Ja | – |
| SC Low Cut<br/><code>sc_hpf_hz</code> · 538201442 | 20 – 1600 Hz | 20 | Ja | – |
| SC High Cut<br/><code>sc_lpf_hz</code> · 652718046 | 120 – 20000 Hz | 20000 | Ja | – |
| Auto Release<br/><code>auto_release</code> · 1062833527 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Detector<br/><code>detector</code> · 1048254406 | 0 – 1 | 0 (Peak) | Ja | Peak · RMS |
| Topology<br/><code>topology</code> · 1196016239 | 0 – 1 | 0 (Feedforward) | Ja | Feedforward · Feedback |
| SC Source<br/><code>sc_source</code> · 852663530 | 0 – 1 | 0 (Internal) | Ja | Internal · External |
| SC Listen<br/><code>sc_listen</code> · 646660758 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |

<a id="fx-limiter"></a>

## 03 · Limiter

Input Gain → Peak- oder True-Peak-Erkennung mit Lookahead → Pegelreduktion → Ceiling. Wähle den Mode und stelle Ceiling sowie Input Gain ein. Beobachte Reduktion und True Peak. Nutze den Limiter für die letzten Pegelspitzen im Bus und prüfe das Ergebnis mit Meter. Lookahead verursacht Latenz. Höheres Oversampling erhöht die Rechenlast.

![VSTi-FX Limiter 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Limiter.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · True Peak -1 dB (Mastering), Broadcast Headroom (Mastering), Sample Peak Safety (Mixing).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Ceiling<br/><code>ceiling_db</code> · 491661120 | -24 – 0 dB | -1 | Ja | – |
| Input Gain<br/><code>input_db</code> · 470715667 | -24 – 36 dB | 0 | Ja | – |
| Lookahead<br/><code>lookahead_ms</code> · 1044844675 | 0 – 20 ms | 5 | Ja | – |
| Release<br/><code>release_ms</code> · 630356190 | 10 – 1000 ms | 110 | Ja | – |
| Mode<br/><code>mode</code> · 3357091 | 0 – 1 | 1 (True Peak) | Ja | Sample Peak · True Peak |
| Oversampling<br/><code>oversampling</code> · 1420097723 | 0 – 2 | 1 (4x) | Ja | 2x · 4x · 8x |
| Auto Release<br/><code>auto_release</code> · 1062833527 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Stereo Link<br/><code>stereo_link_pct</code> · 864555907 | 0 – 100 % | 100 | Ja | – |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |

<a id="fx-ducking"></a>

## 04 · Ducking

Host-Transport, freier Takt, MIDI oder Audio-Trigger steuern eine Hüllkurve. Trigger → Kurvenverlauf → Pegelsteuerung → Dry/Wet. Setze Mode, Division oder Period. Ziehe Kurvenpunkte, wähle sie mit Bild auf/ab oder bewege sie mit Pfeiltasten; Umschalt verändert die Krümmung. Für Kick-Platz im Bass probiere Quarter Note Pump. MIDI/Audio-Trigger hängen vom Host ab. Vier Endpunktparameter sind von der Automation ausgenommen.

![VSTi-FX Ducking 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Ducking.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen. Optionaler Mono-/Stereo-Aux-Eingang.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Quarter Note Pump (EDM), Eighth Note Pulse (EDM), Free Swell (Sound Design), Deep Pump (Factory curves), Tight Kick (Factory curves), Gentle Pulse (Factory curves).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Mode<br/><code>mode</code> · 3357091 | 0 – 3 | 0 (Host Sync) | Ja | Host Sync · Free · MIDI · Audio |
| Division<br/><code>division</code> · 364720301 | 0 – 8 | 3 (1/4) | Ja | 1/32 · 1/16 · 1/8 · 1/4 · 1/2 · 1 Bar · 2 Bars · 4 Bars · 8 Bars |
| Note Form<br/><code>note_form</code> · 1780563185 | 0 – 2 | 0 (Straight) | Ja | Straight · Triplet · Dotted |
| Period<br/><code>period_ms</code> · 566597860 | 20 – 8000 ms | 500 | Ja | – |
| Phase<br/><code>phase_deg</code> · 1721796418 | 0 – 360 deg | 0 | Ja | – |
| Depth<br/><code>depth_pct</code> · 1462014309 | 0 – 100 % | 100 | Ja | – |
| Dry/Wet<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 100 | Ja | – |
| Attack<br/><code>attack_ms</code> · 1668579069 | 0.1 – 50 ms | 1 | Ja | – |
| Release<br/><code>release_ms</code> · 630356190 | 0.1 – 100 ms | 4 | Ja | – |
| Audio Trigger<br/><code>trigger_db</code> · 1363517541 | -60 – 0 dB | -24 | Ja | – |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Point 1 Time<br/><code>node1_time</code> · 219424413 | 0 – 1 | 0 | Nein | – |
| Point 1 Gain<br/><code>node1_gain</code> · 219029327 | 0 – 1 | 0.05 | Ja | – |
| Point 1 Curvature<br/><code>node1_shape</code> · 358741457 | -1 – 1 | 0 | Ja | – |
| Point 2 Time<br/><code>node2_time</code> · 248053564 | 0 – 1 | 0.06 | Ja | – |
| Point 2 Gain<br/><code>node2_gain</code> · 247658478 | 0 – 1 | 0.05 | Ja | – |
| Point 2 Curvature<br/><code>node2_shape</code> · 1246245138 | -1 – 1 | 0 | Ja | – |
| Point 3 Time<br/><code>node3_time</code> · 276682715 | 0 – 1 | 0.2 | Ja | – |
| Point 3 Gain<br/><code>node3_gain</code> · 276287629 | 0 – 1 | 0.26 | Ja | – |
| Point 3 Curvature<br/><code>node3_shape</code> · 2133748819 | -1 – 1 | 0.15 | Ja | – |
| Point 4 Time<br/><code>node4_time</code> · 305311866 | 0 – 1 | 0.38 | Ja | – |
| Point 4 Gain<br/><code>node4_gain</code> · 304916780 | 0 – 1 | 0.66 | Ja | – |
| Point 4 Curvature<br/><code>node4_shape</code> · 873768852 | -1 – 1 | -0.15 | Ja | – |
| Point 5 Time<br/><code>node5_time</code> · 333941017 | 0 – 1 | 0.54 | Ja | – |
| Point 5 Gain<br/><code>node5_gain</code> · 333545931 | 0 – 1 | 0.92 | Ja | – |
| Point 5 Curvature<br/><code>node5_shape</code> · 1761272533 | -1 – 1 | 0 | Ja | – |
| Point 6 Time<br/><code>node6_time</code> · 362570168 | 0 – 1 | 0.7 | Ja | – |
| Point 6 Gain<br/><code>node6_gain</code> · 362175082 | 0 – 1 | 1 | Ja | – |
| Point 6 Curvature<br/><code>node6_shape</code> · 501292566 | -1 – 1 | 0 | Ja | – |
| Point 7 Time<br/><code>node7_time</code> · 391199319 | 0 – 1 | 0.85 | Ja | – |
| Point 7 Gain<br/><code>node7_gain</code> · 390804233 | 0 – 1 | 1 | Ja | – |
| Point 7 Curvature<br/><code>node7_shape</code> · 1388796247 | -1 – 1 | 0 | Ja | – |
| Point 8 Time<br/><code>node8_time</code> · 419828470 | 0 – 1 | 1 | Nein | – |
| Point 8 Gain<br/><code>node8_gain</code> · 419433384 | 0 – 1 | 1 | Ja | – |
| Point 8 Curvature<br/><code>node8_shape</code> · 128816280 | -1 – 1 | 0 | Nein | – |

<a id="fx-reverb"></a>

## 05 · Reverb

Das Hallsignal entsteht aus Vorverzögerung, frühen Reflexionen und einem Nachhallnetzwerk. Eingang → Pre-Delay → Reflexionen und Hall → Klangformung und Dry/Wet. Wähle den Algorithmus und passe Decay, Damping und Breite an. Setze beim Gesang etwas Pre-Delay ein, damit der Direktschall verständlich bleibt. Freeze hält die Hallfahne. Bei Mono entfällt der räumliche Stereo-Eindruck.

![VSTi-FX Reverb 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Reverb.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Warm Hall (Spaces), Small Drum Room (Spaces), Lead Plate (Spaces), Long Wash (Ambient).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Algorithm<br/><code>model</code> · 104069929 | 0 – 4 | 1 (Hall) | Ja | Room · Hall · Plate · Chamber · Ambient |
| Pre-Delay<br/><code>predelay_ms</code> · 476579205 | 0 – 250 ms | 22 | Ja | – |
| Decay<br/><code>decay_s</code> · 1542036782 | 0.1 – 35 s | 2.4 | Ja | – |
| Early Reflections<br/><code>early_pct</code> · 687443461 | 0 – 100 % | 25 | Ja | – |
| Diffusion<br/><code>diffusion_pct</code> · 1592705383 | 0 – 100 % | 70 | Ja | – |
| Damping<br/><code>damping_pct</code> · 1087130660 | 0 – 100 % | 45 | Ja | – |
| Low Cut<br/><code>low_cut_hz</code> · 1935303546 | 20 – 2000 Hz | 70 | Ja | – |
| High Cut<br/><code>high_cut_hz</code> · 1527879020 | 300 – 20000 Hz | 11500 | Ja | – |
| Modulation<br/><code>modulation_pct</code> · 1764640670 | 0 – 100 % | 28 | Ja | – |
| Stereo Width<br/><code>width_pct</code> · 2096282344 | 0 – 200 % | 100 | Ja | – |
| Dry/Wet<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 22 | Ja | – |
| Freeze<br/><code>freeze</code> · 881080983 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |

<a id="fx-delay"></a>

## 06 · Delay

Der Eingang speist Delay-Linien mit Filterung, Modulation und Rückkopplung. Eingang → Delay-Kopf → Filter und Feedback → Ducking der Wiederholungen und Dry/Wet. Wähle Digital oder Tape, stelle Time oder Tempo Sync mit Division ein und passe Feedback an. Probiere bei einem Lead eine punktierte Achtel. Alternierende Ping-Pong-Wiederholungen benötigen Stereo. Freeze hält vorhandene Echos. Synchronisationszeiten werden intern auf 1 bis 8.000 ms begrenzt.

![VSTi-FX Delay 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Delay.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Flat Stereo (Digital), Dotted Ping-Pong (Digital), Warm Slap (Tape).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Routing<br/><code>routing</code> · 1385652422 | 0 – 2 | 1 (Stereo) | Ja | Mono · Stereo · Ping-Pong |
| Model<br/><code>model</code> · 104069929 | 0 – 1 | 0 (Digital) | Ja | Digital · Tape |
| Tempo Sync<br/><code>sync</code> · 3545755 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Time<br/><code>time_ms</code> · 833556568 | 1 – 4000 ms | 375 | Ja | – |
| Division<br/><code>division</code> · 364720301 | 0 – 7 | 5 (1/4) | Ja | 1/32 · 1/16 · 1/8 Triplet · 1/8 · 1/8 Dotted · 1/4 · 1/2 · 1/1 |
| Time Spread<br/><code>spread_pct</code> · 1732108309 | -50 – 50 % | 0 | Ja | – |
| Feedback<br/><code>feedback_pct</code> · 422019367 | 0 – 96 % | 36 | Ja | – |
| Cross-Feedback<br/><code>cross_pct</code> · 1397708898 | 0 – 100 % | 0 | Ja | – |
| Low Cut<br/><code>low_cut_hz</code> · 1935303546 | 20 – 2000 Hz | 20 | Ja | – |
| High Cut<br/><code>high_cut_hz</code> · 1527879020 | 300 – 20000 Hz | 20000 | Ja | – |
| Modulation<br/><code>modulation_pct</code> · 1764640670 | 0 – 100 % | 0 | Ja | – |
| Mod Rate<br/><code>mod_rate_hz</code> · 52536468 | 0.05 – 5 Hz | 0.4 | Ja | – |
| Ducking<br/><code>ducking_db</code> · 833699828 | 0 – 24 dB | 0 | Ja | – |
| Dry/Wet<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 22 | Ja | – |
| Freeze<br/><code>freeze</code> · 881080983 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |

<a id="fx-multiband"></a>

## 07 · Multiband

Frequenzweichen teilen das Hauptsignal in bis zu fünf Bänder. Eingang → Split → Dynamik pro Band → Summe. Wähle Band Count und Crossovers, stelle Threshold, Ratio und Zeitkonstanten je Band ein. Solo und Mute helfen bei der Zuordnung. Bändige zu starken Tiefbass eines Mixes mit geringer Reduktion im unteren Band. Der externe Detektor benötigt Aux-Routing. Bandbearbeitung betrifft die aktiv gewählte Bandzahl.

![VSTi-FX Multiband 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Multiband.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen. Optionaler Mono-/Stereo-Aux-Eingang.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Flat Split (Mixing), Bass Control (Mixing), Wideband Balance (Mixing).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Band Count<br/><code>bands</code> · 93503710 | 0 – 3 | 1 (3) | Ja | 2 · 3 · 4 · 5 |
| Crossover 1<br/><code>crossover_1_hz</code> · 1459996715 | 30 – 18000 Hz | 120 | Ja | – |
| Crossover 2<br/><code>crossover_2_hz</code> · 1460026506 | 30 – 18000 Hz | 420 | Ja | – |
| Crossover 3<br/><code>crossover_3_hz</code> · 1460056297 | 30 – 18000 Hz | 1900 | Ja | – |
| Crossover 4<br/><code>crossover_4_hz</code> · 1460086088 | 30 – 18000 Hz | 6200 | Ja | – |
| Stereo Link<br/><code>link_pct</code> · 1194525468 | 0 – 100 % | 100 | Ja | – |
| Detector Source<br/><code>source</code> · 1250977819 | 0 – 1 | 0 (Internal) | Ja | Internal · External |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Band 1 Threshold<br/><code>band1_threshold_db</code> · 1090598805 | -60 – 0 dB | -18 | Ja | – |
| Band 1 Ratio<br/><code>band1_ratio</code> · 559910568 | 1 – 20 :1 | 1 | Ja | – |
| Band 1 Attack<br/><code>band1_attack_ms</code> · 53815066 | 0.1 – 160 ms | 15 | Ja | – |
| Band 1 Release<br/><code>band1_release_ms</code> · 2112279649 | 8 – 1700 ms | 110 | Ja | – |
| Band 1 Makeup<br/><code>band1_makeup_db</code> · 1819230097 | -18 – 24 dB | 0 | Ja | – |
| Band 1 Expansion<br/><code>band1_expansion</code> · 550597852 | 1 – 6 :1 | 1 | Ja | – |
| Band 1 Solo<br/><code>band1_solo</code> · 1472851618 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Band 1 Mute<br/><code>band1_mute</code> · 1472678876 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Band 2 Threshold<br/><code>band2_threshold_db</code> · 585040180 | -60 – 0 dB | -18 | Ja | – |
| Band 2 Ratio<br/><code>band2_ratio</code> · 1447414249 | 1 – 20 :1 | 1 | Ja | – |
| Band 2 Attack<br/><code>band2_attack_ms</code> · 404347355 | 0.1 – 160 ms | 15 | Ja | – |
| Band 2 Release<br/><code>band2_release_ms</code> · 93878720 | 8 – 1700 ms | 110 | Ja | – |
| Band 2 Makeup<br/><code>band2_makeup_db</code> · 22278738 | -18 – 24 dB | 0 | Ja | – |
| Band 2 Expansion<br/><code>band2_expansion</code> · 901130141 | 1 – 6 :1 | 1 | Ja | – |
| Band 2 Solo<br/><code>band2_solo</code> · 1501480769 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Band 2 Mute<br/><code>band2_mute</code> · 1501308027 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Band 3 Threshold<br/><code>band3_threshold_db</code> · 79481555 | -60 – 0 dB | -18 | Ja | – |
| Band 3 Ratio<br/><code>band3_ratio</code> · 187434282 | 1 – 20 :1 | 1 | Ja | – |
| Band 3 Attack<br/><code>band3_attack_ms</code> · 754879644 | 0.1 – 160 ms | 15 | Ja | – |
| Band 3 Release<br/><code>band3_release_ms</code> · 222961439 | 8 – 1700 ms | 110 | Ja | – |
| Band 3 Makeup<br/><code>band3_makeup_db</code> · 372811027 | -18 – 24 dB | 0 | Ja | – |
| Band 3 Expansion<br/><code>band3_expansion</code> · 1251662430 | 1 – 6 :1 | 1 | Ja | – |
| Band 3 Solo<br/><code>band3_solo</code> · 1530109920 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Band 3 Mute<br/><code>band3_mute</code> · 1529937178 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Band 4 Threshold<br/><code>band4_threshold_db</code> · 1721406578 | -60 – 0 dB | -18 | Ja | – |
| Band 4 Ratio<br/><code>band4_ratio</code> · 1074937963 | 1 – 20 :1 | 1 | Ja | – |
| Band 4 Attack<br/><code>band4_attack_ms</code> · 1105411933 | 0.1 – 160 ms | 15 | Ja | – |
| Band 4 Release<br/><code>band4_release_ms</code> · 352044158 | 8 – 1700 ms | 110 | Ja | – |
| Band 4 Makeup<br/><code>band4_makeup_db</code> · 723343316 | -18 – 24 dB | 0 | Ja | – |
| Band 4 Expansion<br/><code>band4_expansion</code> · 1602194719 | 1 – 6 :1 | 1 | Ja | – |
| Band 4 Solo<br/><code>band4_solo</code> · 1558739071 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Band 4 Mute<br/><code>band4_mute</code> · 1558566329 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Band 5 Threshold<br/><code>band5_threshold_db</code> · 1215847953 | -60 – 0 dB | -18 | Ja | – |
| Band 5 Ratio<br/><code>band5_ratio</code> · 1962441644 | 1 – 20 :1 | 1 | Ja | – |
| Band 5 Attack<br/><code>band5_attack_ms</code> · 1455944222 | 0.1 – 160 ms | 15 | Ja | – |
| Band 5 Release<br/><code>band5_release_ms</code> · 481126877 | 8 – 1700 ms | 110 | Ja | – |
| Band 5 Makeup<br/><code>band5_makeup_db</code> · 1073875605 | -18 – 24 dB | 0 | Ja | – |
| Band 5 Expansion<br/><code>band5_expansion</code> · 1952727008 | 1 – 6 :1 | 1 | Ja | – |
| Band 5 Solo<br/><code>band5_solo</code> · 1587368222 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Band 5 Mute<br/><code>band5_mute</code> · 1587195480 | 0 – 1 | 0 (Off) | Ja | Off · On |

<a id="fx-saturation"></a>

## 08 · Saturation

Nichtlineare Kennlinien erzeugen Obertöne. Input Gain → Modell mit Drive, Bias und Tone → Output Gain und Dry/Wet. Wähle ein Modell, steigere Drive und gleiche den Pegel beim Bypass-Vergleich aus. Mische für mehr Präsenz am Bass nur einen Teil des Effekts bei. Höheres Oversampling kostet Rechenzeit. Auto Gain und Pegelabgleich dienen dem Vergleich.

![VSTi-FX Saturation 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Saturation.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Tube Colour (Analog), Tape on Drums (Analog), Hard Peak Shaping (Clipping).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Model<br/><code>model</code> · 104069929 | 0 – 5 | 0 (Tube) | Ja | Tube · Tape · Transistor · Soft Clip · Hard Clip · Waveshape |
| Input Gain<br/><code>input_db</code> · 470715667 | -24 – 24 dB | 0 | Ja | – |
| Drive<br/><code>drive_db</code> · 1549202259 | -6 – 36 dB | 6 | Ja | – |
| Bias<br/><code>bias</code> · 3023545 | -0.6 – 0.6 | 0 | Ja | – |
| Tone<br/><code>tone_hz</code> · 1006254847 | 650 – 20000 Hz | 17500 | Ja | – |
| Output Gain<br/><code>output_db</code> · 28191868 | -24 – 24 dB | 0 | Ja | – |
| Dry/Wet<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 100 | Ja | – |
| Oversampling<br/><code>oversampling</code> · 1420097723 | 0 – 3 | 2 (4x) | Ja | Off · 2x · 4x · 8x |
| Auto Gain<br/><code>compensate</code> · 1414150455 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |

<a id="fx-gate"></a>

## 09 · Gate

Ein interner oder externer Detektor steuert Gate, Expansion oder das Pattern. Eingang beziehungsweise Aux → Detektor → Schwelle und Hüllkurve → Pegelbearbeitung. Stelle Threshold, Hysteresis, Hold und Release so ein, dass Wortenden oder Drum-Ausklänge erhalten bleiben. Für Pattern Gate bearbeite die Step-Schalter in der scrollbaren Liste. Externes Keying und transportgebundenes Pattern hängen von Hostdaten ab.

![VSTi-FX Gate 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Gate.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen. Optionaler Mono-/Stereo-Aux-Eingang.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Noise Gate (Dynamics), Floor Expander (Dynamics), Four on the Floor (Rhythm).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Mode<br/><code>mode</code> · 3357091 | 0 – 2 | 0 (Gate) | Ja | Gate · Expander · Rhythm |
| Threshold<br/><code>threshold_db</code> · 743813330 | -78 – 0 dB | -32 | Ja | – |
| Attack<br/><code>attack_ms</code> · 1668579069 | 0.1 – 150 ms | 1.5 | Ja | – |
| Hold<br/><code>hold_ms</code> · 1091752230 | 0 – 500 ms | 35 | Ja | – |
| Release<br/><code>release_ms</code> · 630356190 | 2 – 2000 ms | 90 | Ja | – |
| Hysteresis<br/><code>hysteresis_db</code> · 109784966 | 0 – 24 dB | 4 | Ja | – |
| Range<br/><code>range_db</code> · 252859072 | 0 – 90 dB | 60 | Ja | – |
| Expansion Ratio<br/><code>ratio</code> · 108285963 | 1 – 8 :1 | 2 | Ja | – |
| SC Low Cut<br/><code>sc_hpf_hz</code> · 538201442 | 20 – 2000 Hz | 20 | Ja | – |
| SC High Cut<br/><code>sc_lpf_hz</code> · 652718046 | 300 – 20000 Hz | 20000 | Ja | – |
| Detector Source<br/><code>source</code> · 1250977819 | 0 – 1 | 0 (Internal) | Ja | Internal · External |
| Pattern Length<br/><code>division</code> · 364720301 | 0 – 3 | 1 (1 Bar) | Ja | Half Bar · 1 Bar · 2 Bars · 4 Bars |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Step 1<br/><code>step1</code> · 109761253 | 0 – 1 | 1 (On) | Ja | Off · On |
| Step 2<br/><code>step2</code> · 109761254 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Step 3<br/><code>step3</code> · 109761255 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Step 4<br/><code>step4</code> · 109761256 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Step 5<br/><code>step5</code> · 109761257 | 0 – 1 | 1 (On) | Ja | Off · On |
| Step 6<br/><code>step6</code> · 109761258 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Step 7<br/><code>step7</code> · 109761259 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Step 8<br/><code>step8</code> · 109761260 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Step 9<br/><code>step9</code> · 109761261 | 0 – 1 | 1 (On) | Ja | Off · On |
| Step 10<br/><code>step10</code> · 1255115243 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Step 11<br/><code>step11</code> · 1255115244 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Step 12<br/><code>step12</code> · 1255115245 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Step 13<br/><code>step13</code> · 1255115246 | 0 – 1 | 1 (On) | Ja | Off · On |
| Step 14<br/><code>step14</code> · 1255115247 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Step 15<br/><code>step15</code> · 1255115248 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Step 16<br/><code>step16</code> · 1255115249 | 0 – 1 | 0 (Off) | Ja | Off · On |

<a id="fx-stereo"></a>

## 10 · Stereo

Eine L/R- und Mid/Side-Matrix bearbeitet Breite, Balance und Polarität. Eingang → Kanal-/Matrixbearbeitung und optionales Bass Mono → Ausgang und Anzeige. Stelle Width ein, kontrolliere die Anzeige und nutze die Monitor-Auswahl. Bei Synth-Flächen vergleiche die verbreiterte Version mit der Monosumme. Ein Mono-Hauptbus bietet kein unabhängiges Seitensignal.

![VSTi-FX Stereo 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Stereo.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Flat Stereo (Monitoring), Mono Check (Monitoring), Focused Low End (Mixing).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Width<br/><code>width_pct</code> · 2096282344 | 0 – 200 % | 100 | Ja | – |
| Balance<br/><code>balance_pct</code> · 1646952702 | -100 – 100 % | 0 | Ja | – |
| Mid Gain<br/><code>mid_db</code> · 1073137109 | -24 – 18 dB | 0 | Ja | – |
| Side Gain<br/><code>side_db</code> · 2085224550 | -24 – 18 dB | 0 | Ja | – |
| Bass Crossover<br/><code>bass_crossover_hz</code> · 1733917053 | 30 – 600 Hz | 125 | Ja | – |
| Monitor<br/><code>audit</code> · 93166555 | 0 – 2 | 0 (Stereo) | Ja | Stereo · Mono · Side |
| Bass Mono<br/><code>bass_mono</code> · 731668547 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Swap L/R<br/><code>swap</code> · 3543443 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Invert Left<br/><code>invert_left</code> · 916696784 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Invert Right<br/><code>invert_right</code> · 505973875 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |

<a id="fx-chorus"></a>

## 11 · Chorus

Ein LFO moduliert die gewählte Schaltung, etwa Chorus, Flanger, Phaser, Vibrato, Tremolo oder Auto-Pan. Eingang → modulierte Schaltung → Feedback soweit im Modus aktiv → Mix. Wähle Mode und LFO Shape, stelle Rate oder Tempo Sync und dann Depth ein. Für einen breiten Synth beginne mit langsamem Chorus. Stereo Phase und Auto-Pan entfalten ihren räumlichen Effekt in Stereo.

![VSTi-FX Chorus 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Chorus.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Wide Chorus (Modulation), Slow Tape Flange (Modulation), Quarter Note Pan (Rhythm).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Mode<br/><code>mode</code> · 3357091 | 0 – 6 | 0 (Chorus) | Ja | Chorus · Ensemble · Flanger · Phaser · Vibrato · Tremolo · Auto-Pan |
| LFO Shape<br/><code>wave</code> · 3642105 | 0 – 4 | 0 (Sine) | Ja | Sine · Triangle · Ramp Up · Ramp Down · Square |
| Rate<br/><code>rate_hz</code> · 983464145 | 0.03 – 20 Hz | 0.65 | Ja | – |
| Depth<br/><code>depth_pct</code> · 1462014309 | 0 – 100 % | 45 | Ja | – |
| Feedback<br/><code>feedback_pct</code> · 422019367 | -85 – 85 % | 0 | Ja | – |
| Stereo Phase<br/><code>phase_deg</code> · 1721796418 | 0 – 180 deg | 90 | Ja | – |
| Tempo Sync<br/><code>sync</code> · 3545755 | 0 – 1 | 0 (Off) | Ja | Off · On |
| LFO Period<br/><code>division</code> · 364720301 | 0 – 7 | 3 (1/4) | Ja | 1/16 · 1/8 · 1/8 Dotted · 1/4 · 1/4 Dotted · 1/2 · 1 Bar (4/4) · 2 Bars (4/4) |
| Mix<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 50 | Ja | – |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |

<a id="fx-transient"></a>

## 12 · Transient

Eine Hüllkurvenanalyse unterscheidet schnelle Attack-Anteile und langsamere Sustain-Anteile. Eingang → Transientenerkennung → Attack-/Sustain-Gain → Output und Mix. Stelle Sensitivity ein und beobachte die Aktivitätsanzeige. Betone für eine Snare die Attack oder kürze mit negativem Sustain den Ausklang. Bei Multiband bestimmt Crossover die Aufteilung.

![VSTi-FX Transient 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Transient.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Neutral (Dynamics), Tight Kit (Drums), Soften Picks (Dynamics).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Attack<br/><code>attack_db</code> · 1668578773 | -18 – 18 dB | 0 | Ja | – |
| Sustain<br/><code>sustain_db</code> · 1312798746 | -18 – 18 dB | 0 | Ja | – |
| Sensitivity<br/><code>sensitivity_pct</code> · 1599248193 | 0 – 100 % | 60 | Ja | – |
| Multiband<br/><code>split</code> · 109648666 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Crossover<br/><code>crossover_hz</code> · 926659613 | 100 – 8000 Hz | 850 | Ja | – |
| Output<br/><code>output_db</code> · 28191868 | -18 – 12 dB | 0 | Ja | – |
| Mix<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 100 | Ja | – |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |

<a id="fx-filter"></a>

## 13 · Filter

Das Filter formt den Klang mit auswählbarer Charakteristik, Steilheit, Resonanz und LFO. Eingang → Filtermodell und Stufen → Effektanteil. Wähle Mode, Model und Slope, stelle Cutoff und Resonance ein und prüfe den Verlauf. Automatisiere für einen Techno-Build den Cutoff oder synchronisiere den LFO. Die kleinen Signalpegel zugrunde liegende Kurve ist eine Orientierung, wenn Drive das reale Signal nichtlinear formt.

![VSTi-FX Filter 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Filter.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Clean Low-Pass (Filters), Tempo Sweep (Modulation), Warm Envelope (Modulation).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Mode<br/><code>mode</code> · 3357091 | 0 – 4 | 0 (Low-Pass) | Ja | Low-Pass · High-Pass · Band-Pass · Notch · Comb |
| Model<br/><code>model</code> · 104069929 | 0 – 2 | 0 (Clean) | Ja | Clean · Warm · Driven |
| Slope<br/><code>stages</code> · 1254989109 | 0 – 3 | 0 (1 × 12 dB) | Ja | 1 × 12 dB · 2 × 12 dB · 3 × 12 dB · 4 × 12 dB |
| Cutoff<br/><code>cutoff_hz</code> · 199910052 | 20 – 20000 Hz | 1800 | Ja | – |
| Resonance<br/><code>q</code> · 113 | 0.25 – 9 | 0.7071068 | Ja | – |
| Drive<br/><code>drive_db</code> · 1549202259 | 0 – 24 dB | 0 | Ja | – |
| LFO Shape<br/><code>wave</code> · 3642105 | 0 – 4 | 0 (Sine) | Ja | Sine · Triangle · Ramp Up · Ramp Down · Square |
| LFO Rate<br/><code>rate_hz</code> · 983464145 | 0.03 – 20 Hz | 0.7 | Ja | – |
| Tempo Sync<br/><code>sync</code> · 3545755 | 0 – 1 | 0 (Off) | Ja | Off · On |
| LFO Period<br/><code>division</code> · 364720301 | 0 – 7 | 3 (1/4) | Ja | 1/16 · 1/8 · 1/8 Dotted · 1/4 · 1/4 Dotted · 1/2 · 1 Bar (4/4) · 2 Bars (4/4) |
| LFO Depth<br/><code>lfo_oct</code> · 91773974 | 0 – 4 oct | 0 | Ja | – |
| Envelope Depth<br/><code>env_oct</code> · 557197006 | -4 – 4 oct | 0 | Ja | – |
| Env Attack<br/><code>attack_ms</code> · 1668579069 | 0.3 – 250 ms | 5 | Ja | – |
| Env Release<br/><code>release_ms</code> · 630356190 | 4 – 2000 ms | 90 | Ja | – |
| Mix<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 100 | Ja | – |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |

<a id="fx-deesser"></a>

## 14 · DeEsser

Ein Banddetektor schätzt Zischenergie. Eingang → Zischband-Detektor → Reduktion per Split Band oder Wideband → Ausgang. Stelle Band Low und Band High ein, prüfe das Band mit Listen und reguliere Threshold und Range. Nutze Split Band für gezielte Zischreduktion im Gesang und kontrolliere das Ergebnis mit Listen aus. Die Wirkung hängt von einer passenden Frequenzauswahl ab.

![VSTi-FX DeEsser 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/DeEsser.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Split Presence (Vocals), Adaptive Voice (Vocals), Fine Treble (Mixing).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Band Low<br/><code>low_hz</code> · 1050615261 | 1000 – 12500 Hz | 4500 | Ja | – |
| Band High<br/><code>high_hz</code> · 915478735 | 1800 – 20000 Hz | 10500 | Ja | – |
| Threshold<br/><code>threshold_db</code> · 743813330 | -65 – -2 dB | -29 | Ja | – |
| Range<br/><code>range_db</code> · 252859072 | 0 – 30 dB | 10 | Ja | – |
| Attack<br/><code>attack_ms</code> · 1668579069 | 0.15 – 35 ms | 1.5 | Ja | – |
| Release<br/><code>release_ms</code> · 630356190 | 5 – 550 ms | 65 | Ja | – |
| Processing<br/><code>mode</code> · 3357091 | 0 – 1 | 1 (Split Band) | Ja | Broadband · Split Band |
| Auto Sensitivity<br/><code>auto_sensitivity</code> · 1231834127 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Listen<br/><code>listen</code> · 1044975047 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |

<a id="fx-pitch"></a>

## 15 · Pitch

Der Detektor schätzt einen Grundton. Eingang → Tonhöhenerkennung und Ziel aus Scale/Key → spektrale Tonhöhenverschiebung und Formantregelung → Mix. Wähle Scale und Key, stelle Correction und Retune Speed ein und beobachte Detected und Target. Nutze es für eine einzelne Gesangs- oder Lead-Linie. Polyphone Akkorde sind kein geeigneter Eingang für die Grundtonkorrektur. Qualität und Host-Offline-Modus beeinflussen Latenz beziehungsweise Rechenaufwand.

![VSTi-FX Pitch 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Pitch.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Natural Chromatic (Vocals), Fast Correction (Vocals), Fifth Up (Creative).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Scale<br/><code>scale</code> · 109250890 | 0 – 4 | 0 (Chromatic) | Ja | Chromatic · Major · Natural Minor · Major Pentatonic · Minor Pentatonic |
| Key<br/><code>root</code> · 3506402 | 0 – 11 | 0 (C) | Ja | C · C# · D · D# · E · F · F# · G · G# · A · A# · B |
| Correction<br/><code>strength_pct</code> · 1801332707 | 0 – 100 % | 100 | Ja | – |
| Retune Speed<br/><code>retune_ms</code> · 1216836026 | 2 – 450 ms | 45 | Ja | – |
| Humanize<br/><code>humanize_pct</code> · 150933929 | 0 – 100 % | 25 | Ja | – |
| Pitch Shift<br/><code>shift_st</code> · 1622122302 | -12 – 12 st | 0 | Ja | – |
| Preserve Formants<br/><code>formants_pct</code> · 1836848722 | 0 – 100 % | 70 | Ja | – |
| Quality<br/><code>quality</code> · 651215103 | 0 – 2 | 0 (Host Auto) | Nein | Host Auto · Realtime · High Quality |
| Mix<br/><code>mix_pct</code> · 1073477758 | 0 – 100 % | 100 | Ja | – |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |

<a id="fx-meter"></a>

## 16 · Meter

Der Ausgang reicht das Eingangssignal durch. Der Analysezweig zeigt Sample Peak, True Peak, RMS, Lautheit, LRA, Korrelation und Clipping. Drücke Reset vor einer neuen Messung und spiele den gewünschten Abschnitt vollständig ab. Setze Meter nach dem Master-Limiter. Bypass pausiert die Messung. Meter hat keinen Factory-Preset-Browser.

![VSTi-FX Meter 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Meter.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Keine.

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Reset<br/><code>reset</code> · 108404047 | 0 – 1 | 0 (Off) | Ja | Off · On |
| Bypass<br/><code>bypass</code> · 773352680 | 0 – 1 | 0 (Off) | Ja | Off · On |

<a id="fx-oscilloscope"></a>

## 17 · Oscilloscope

Der Audiopfad bleibt durchgeschleift. Ein Seitenzweig zeichnet Samples über die Zeit und richtet die Anzeige am Trigger aus. Stelle Time Basis ein, wähle Trigger Source und Trigger Edge und passe Display Gain an. Prüfe Kick- oder Bass-Wellenformen und friere die Ansicht mit Freeze ein. Die Anzeigeverstärkung verändert den Audiopegel nicht.

![VSTi-FX Oscilloscope 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Oscilloscope.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Stereo Triggered (Monitoring), Mid Side Comparison (Monitoring).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| Time Basis<br/><code>duration_ms</code> · 1669418033 | 0.5 – 500 ms | 20 | Ja | – |
| Channels<br/><code>channels</code> · 1432626128 | 0 – 4 | 0 (Stereo Overlay) | Ja | Stereo Overlay · Stereo Stacked · Mid / Side · Left · Right |
| Trigger<br/><code>trigger</code> · 1087591864 | 0 – 2 | 1 (Auto) | Ja | Free · Auto · Normal |
| Trigger Source<br/><code>trigger_source</code> · 361476226 | 0 – 2 | 0 (Left) | Ja | Left · Right · Mid |
| Trigger Edge<br/><code>trigger_edge</code> · 375366628 | 0 – 1 | 0 (Rising) | Ja | Rising · Falling |
| Trigger Level<br/><code>trigger_level</code> · 905456189 | -1 – 1 | 0 | Ja | – |
| Display Gain<br/><code>display_gain_db</code> · 899407553 | -18 – 30 dB | 0 | Ja | – |
| Freeze<br/><code>freeze</code> · 881080983 | 0 – 1 | 0 (Off) | Ja | Off · On |

<a id="fx-spectrum"></a>

## 18 · Spectrum

Der Audiopfad bleibt durchgeschleift. Die FFT erzeugt ein Frequenzbild mit Glättung und optionalem Peak Hold. Wähle FFT Size und Channels, stelle Smoothing sowie Display Range ein. Vergleiche Bass und Kick vor und nach Equalizer anhand ihrer Frequenzverteilung. Größere FFT-Größen bieten feinere Frequenzauflösung und reagieren träger auf kurze Ereignisse.

![VSTi-FX Spectrum 0.3.0 · Originaleditor aus Windows-QA](../../Screenshots/Spectrum.png)

**Hauptbus** · Mono oder Stereo mit übereinstimmenden Ein-/Ausgängen.

**Automation** · Siehe Auto. in der Tabelle. Diskrete Optionen beginnen bei Index 0.

**Factory-Varianten** · Stereo Spectrum (Monitoring), Mid Side Detail (Monitoring).

| Parameter / IDs | Bereich / Einheit | Standard | Auto. | Auswahl |
| --- | --- | --- | --- | --- |
| FFT Size<br/><code>fft_size</code> · 1121336748 | 0 – 4 | 2 (2048) | Ja | 512 · 1024 · 2048 · 4096 · 8192 |
| Channels<br/><code>channels</code> · 1432626128 | 0 – 2 | 0 (Left / Right) | Ja | Left / Right · Mid / Side · Mid |
| Smoothing<br/><code>smoothing_ms</code> · 1487745617 | 0 – 1500 ms | 140 | Ja | – |
| Peak Hold<br/><code>peak_hold</code> · 554037279 | 0 – 1 | 1 (On) | Ja | Off · On |
| Display Range<br/><code>range_db</code> · 252859072 | 24 – 132 dB | 90 | Ja | – |
| Top of Display<br/><code>top_db</code> · 1279439784 | -30 – 18 dBFS | 3 | Ja | – |

<a id="chapter-19"></a>

## 19 · Typische Effektketten

Die folgenden Ketten sind Ausgangspunkte. Höre nach jeder Stufe, vergleiche mit Bypass und passe Reihenfolge und Intensität an das Material an.

- Drums, Techno und Rock: Equalizer → Compressor → Transient → Saturation. Entferne Störfrequenzen, fange Peaks ein und forme Attack und Sustain. Halte den Drive bei schon dichtem Material niedrig.
- Bass, House und EDM: Equalizer → Compressor → Saturation → Limiter. Räume den Tiefbass auf, stabilisiere den Pegel und füge bei Bedarf Obertöne für kleine Lautsprecher hinzu. Nutze Ducking bei Bedarf zusätzlich im Host-Sync-Modus.
- Supersaw, Trance und EDM: Equalizer → Chorus → Stereo → Reverb. Räume Platz für den Bass frei, moduliere den Synth, stelle dann die Breite ein und prüfe die Monosumme.
- Lead und Pop: Equalizer → Compressor → Delay → Reverb. Starte mit kurzem Hall und niedrigem Delay-Mix. Nutze Tempo Sync für rhythmische Wiederholungen.
- Gesang: Gate → Equalizer → DeEsser → Compressor → Reverb. Stelle das Gate so ein, dass Wortenden erhalten bleiben. Höre mit Listen in das Zischband. Setze Pitch bei einer einzelnen gesungenen Linie ein und prüfe Tonart sowie Latenz.
- Master, Mixing und Mastering: Equalizer → Multiband → Limiter → Meter. Beginne mit kleinen Änderungen, vergleiche bei gleichem Pegel und setze Meter zum Schluss für Lautheit und True Peak ein.

<a id="chapter-20"></a>

## 20 · Fehlerbehebung

- Plugin fehlt: Prüfe VST3-Suchpfad, vollständiges Bundle, Architektur und Duplikate. Starte den Scan nach geschlossener Installation erneut.
- Kein Aux-Signal: Prüfe Host-Routing, Busaktivierung, Eingangsauswahl und Triggerpegel. Wechsle bei tempoabhängigen Ducking-Projekten bei Bedarf zu Host Sync.
- Kein Linux-Editor: Prüfe zuerst einen lokalen X11-Host, Paketabhängigkeiten und Leserechte. Unterscheide ein lokales Editorproblem von einem Remote-Bildproblem.
- Aussetzer: Prüfe Audiopuffer, CPU-Last, Pitch-Qualität und Oversampling. Isoliere den betroffenen Effekt mit einer kurzen Projektkopie.
- Windows-Update stoppt: Schließe Hosts, prüfe den Installationspfad und bewahre migration.json sowie steps.log unter %ProgramFiles%\VSTi-FX\Backups auf. Bei Hashabweichungen oder einem alten Journal ist eine manuelle Prüfung erforderlich.

<a id="chapter-21"></a>

## 21 · Bekannte Einschränkungen

Die technische Abnahme großer Echtzeit-, DSP-Last- und Clusterstufen ist teilweise offen. Frühere Tests erfassten Callback- und Worker-Fristverletzungen. System-DPI, isolierte Host-Szenarien und Mixcraft-Automation sind teilweise offen. Die Anwenderabnahme bestätigt praktische Funktion im geprüften Umfang. Bei OpenDAW 1.0.1 Final bleiben lokale Ubuntu-Editoren verfügbar, während die Remote-Übertragung vom Ubuntu-Worker zum Windows-Master trotz bestätigter Fensterfreigabe kein Bild zeigte. Der Befund ist für OpenDAW 1.0.2 vorgemerkt.

<a id="chapter-22"></a>

## 22 · Deinstallation und Rollback

Windows: Schließe die Hosts und entferne VSTi-FX unter „Installierte Apps“. Bei einem abgebrochenen aktuellen Installer-Lauf starte Setup oder Update erneut, damit das Journal geprüft wird. Geprüfte Ausgangsbundles werden bei einem noch offenen Dateitausch zurückverschoben. Ein bereits verifizierter Dateitausch kann die Registrierung nachholen. Für ein bewusstes Downgrade verwende die archivierten alten Pakete oder die geprüften Sicherungen außerhalb paralleler VST3-Suchpfade.

Ubuntu: Entferne vsti-fx mit sudo apt remove vsti-fx. Für ein archiviertes älteres Paket nutze sudo apt install --allow-downgrades ./DATEI.deb. Entferne portable Kopien durch Entfernen der zugehörigen Bundles aus dem Scanpfad. Bewahre Projekte und Benutzer-Presets separat auf.

<a id="chapter-23"></a>

## 23 · Versionshistorie

0.1.0 ist der historische Stand für Kompatibilitäts- und Migrationsprüfungen. 0.3.0 vereinheitlicht die Produktversion der Suite aus 18 Plugins. Die Distribution der Phasen K und L ergänzt die zweisprachige Dokumentation und korrigiert die Windows-Sprache sowie den Journal-Wiederanlauf. Das Debian-Paket steigt auf Revision 0.3.0-2.

<a id="chapter-24"></a>

## 24 · Lizenzinformationen

VSTi-FX und JUCE 8.0.16 werden in dieser Distribution unter GNU AGPLv3 bereitgestellt. Das Steinberg VST3 SDK 3.8.0 steht unter MIT. Die Lizenztexte, Drittanbieterhinweise und Build-Anweisungen liegen im Auslieferungsumfang und im korrespondierenden Quellarchiv. Siehe auch [GNU AGPLv3](https://www.gnu.org/licenses/agpl-3.0.html).
