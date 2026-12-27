# Update und Rollback

Schließe die DAW und sichere Projekte sowie exportierte .vstifx-Presets vor einem Versionswechsel.

- **Windows**. Verwende den NSIS-Update-Assistenten für eine bekannte Vorinstallation. Prüfe die Liste unterstützter Altversionen und Duplikate. Entferne ein registriertes historisches MSI vor der Migration über „Installierte Apps“. Starte nach einem Prozessabbruch den Installer mit demselben Ziel erneut. Er prüft das Journal in %ProgramFiles%\VSTi-FX\Backups sowie die darin erfassten Dateien und Sicherungen. Ein unbekanntes altes Journal oder abweichende Hashes erfordern eine manuelle Prüfung. Verwende zum gezielten Downgrade archivierte Installer oder verifizierte Sicherungen und halte pro Class-ID nur ein Bundle im Suchpfad.
- **Ubuntu**. Installiere die lokale Update.deb-Datei mit sudo apt install. Für ein gezieltes Downgrade verwende sudo apt install --allow-downgrades ./ARCHIVIERTES-PAKET.deb. Das DEB-Paket heißt vsti-fx. Nutze das zur gewünschten Revision gehörende Archiv.
- **Portable**. Entferne vorhandene Bundles aus dem Scanpfad, bevor du andere Versionen ablegst. Belasse jedes .vst3-Bundle als vollständiges Verzeichnis und starte anschließend den Scan erneut.

[Vollständiges Handbuch](Manual/DE/VSTi-FX-0.3.0-Benutzerhandbuch-DE.html#chapter-22)
