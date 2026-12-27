# Update and rollback

Close the DAW and keep a copy of the projects and exported .vstifx presets before changing versions.

- **Windows**. Use the NSIS Update executable for a known previous installation. Review the list of eligible older or duplicate bundles. Remove a registered historical MSI through Installed apps before migration. After a process interruption, rerun the installer with the same destination. It checks its journal under %ProgramFiles%\VSTi-FX\Backups and verifies the recorded files and backups. An unrecognized older journal or a hash mismatch requires manual review. For a deliberate downgrade, use the archived installer or verified backups and keep just one bundle per class ID in scanned paths.
- **Ubuntu**. Run apt install with the local Update.deb file and sudo. For a deliberate downgrade use sudo apt install --allow-downgrades ./ARCHIVED-PACKAGE.deb. The DEB package name is vsti-fx. Use the matching archive when restoring a particular revision.
- **Portable**. Remove the bundles from the scanned location before placing a different version there. Keep each .vst3 directory intact, and rescan afterwards.

[Full manual](Manual/EN/VSTi-FX-0.3.0-User-Manual-EN.html#chapter-22)
