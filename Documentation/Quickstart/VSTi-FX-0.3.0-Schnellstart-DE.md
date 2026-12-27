# Schnellstart

**VSTi-FX 0.3.0 · DE**

## Inhaltsverzeichnis

- [Windows-Erstinstallation](#step-1)
- [Ubuntu-Erstinstallation](#step-2)
- [Portable-Installation](#step-3)
- [Plugin-Scan in OpenDAW](#step-4)
- [Plugin-Scan in Mixcraft](#step-5)
- [Ersten Effekt verwenden](#first-effect)

<a id="step-1"></a>

## Windows-Erstinstallation

Speichere deine Projekte und schließe alle VST3-Hosts. Starte VSTi-FX-0.3.0-Windows-x64-Setup.exe, wähle Deutsch oder Englisch und bestätige den DAW-Hinweis. Das Standardziel ist C:\Program Files\Common Files\VST3\VSTi-FX. Ein eigenes Ziel muss ein lokaler Ordner namens VSTi-FX sein. Wähle die benötigten Plugins aus. Alle 18 sind vorausgewählt. Auf der Abschlussseite kannst du das Handbuch öffnen. Starte danach deinen Host und scanne VST3 neu.

<a id="step-2"></a>

## Ubuntu-Erstinstallation

Öffne im Downloadordner ein Terminal. Installiere mit sudo apt install ./VSTi-FX-0.3.0-Linux-x86_64.deb. Die Bundles liegen unter /usr/lib/vst3/VSTi-FX/. Die HTML- und PDF-Handbücher findest du unter /usr/share/doc/vsti-fx/. Starte den Host mit deinem normalen Konto und scanne den VST3-Pfad neu.

<a id="step-3"></a>

## Portable-Installation

Entpacke unter Windows das ZIP in einen vom Host gescannten VST3-Pfad oder füge den entpackten Ordner im Host hinzu, sofern er benutzerdefinierte Pfade unterstützt. Unter Ubuntu erstelle beispielsweise ~/.vst3 und entpacke mit tar -xzf VSTi-FX-0.3.0-Linux-x86_64-Portable.tar.gz -C ~/.vst3. Belasse jedes .vst3-Bundle als vollständiges Verzeichnis. Verwende pro Host nur eine Kopie je Class-ID. Öffne Documentation im entpackten VSTi-FX-Ordner.

<a id="step-4"></a>

## Plugin-Scan in OpenDAW

Öffne in OpenDAW 1.0.1 Final den VST3-Browser und starte den Scan. Suche in der Effektliste nach VSTi-FX. Füge zum Test ein Plugin in einen FX-Slot ein, öffne seinen Editor und spiele ein Signal ab. Fehlt ein Plugin, prüfe Suchpfad, Version und doppelte Class-IDs. Teste Ubuntu-Editoren lokal. Die Remote-Bildübertragung vom Ubuntu-Worker ist als OpenDAW-Befund offen.

<a id="step-5"></a>

## Plugin-Scan in Mixcraft

Öffne in Mixcraft 10.6 die Plugin-Einstellungen und lasse die VST3-Effekte erneut scannen. Mit dem Standardpfad sollte Mixcraft die Bundles automatisch erkennen. Wähle den gewünschten Effekt in der FX-Liste einer Spur aus und öffne den Editor. Prüfe bei einem fehlenden Effekt auch, ob Mixcraft ihn deaktiviert oder beim früheren Scan zurückgewiesen hat.

<a id="first-effect"></a>

## Ersten Effekt verwenden

Wähle Equalizer im FX-Slot. Starte mit Flat. Senke einen Bereich im Bell-Band leicht ab und vergleiche mit Bypass. Speichere dein Projekt. Nutze Export für ein separates Preset.

[Benutzerhandbuch](../Manual/DE/VSTi-FX-0.3.0-Benutzerhandbuch-DE.html) · [Parameterreferenz](../ParameterReference/VSTi-FX-0.3.0-Parameterreferenz-DE.html)
