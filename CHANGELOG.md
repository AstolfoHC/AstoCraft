# Changelog

All notable changes to AstoCraft are documented here.
Format based on [Keep a Changelog](https://keepachangelog.com/), versioning
follows [Semantic Versioning](https://semver.org/).

## [Unreleased]

### Added

- AstoCraft identity (application id `com.astolfo.astocraft`, dedicated
  `AstoCraft` data directory and `astocraft.cfg` configuration file).
- AstoCraft Dark and AstoCraft Light themes with crimson accents.
- Secure account-token storage: tokens move from `accounts.json` into the OS
  credential store (libsecret, Windows Credential Manager, macOS Keychain),
  with automatic migration and no plaintext fallback.
- Authentication payload logging is redacted.
- Account manager documentation and a credential-store unit test.
- AstoCraft icon set, desktop entry and AppStream metadata.
- Portable Linux bundle and AppImage packaging script
  (`scripts/package-linux-portable.sh`), also produced by CI.
- Project documentation (architecture, builds, CI/CD, release process) and
  AstoCraft GitHub Actions workflows.

### Changed

- Base imported from Prism Launcher 12.0.0; offline-profile support ported
  from Freesm Launcher.
- AstoCraft versions independently from upstream; releases use `v*` tags.
- Updater now targets the AstoCraft GitHub repository.

### Security

- CurseForge API keys are no longer inherited; supply your own at build time
  with `-DLauncher_CURSEFORGE_API_KEY=...`.

## [0.1.0] - TBD

First AstoCraft development release. Not yet published.
