# AstoCraft Architecture

AstoCraft is a C++23/Qt 6 desktop application built with CMake. It is a fork of
Prism Launcher 12.0.0 (itself derived from PolyMC and MultiMC), with
offline-profile support ported from Freesm Launcher. This document describes
the code layout, the fork model and the AstoCraft-specific layers.

## 1. Process model

A single GUI process (`AstoCraft`) hosts everything:

- `launcher/main.cpp` — entry point, application bootstrap, resource init.
- `launcher/Application.{h,cpp}` — application singleton: settings, paths,
  instance list, account list, theme manager, network, update checks.
- `launcher/LaunchController.*` — orchestrates a game launch (auth, classpath,
  JVM arguments, process supervision).
- Minecraft work (downloads, extraction, hashing) runs in QtConcurrent tasks
  with progress reported to the UI through `Task` objects.

## 2. Directory layout

```
launcher/
  accounts/            account UI models
  minecraft/
    auth/              authentication framework (Microsoft, offline)
      steps/           composable auth steps (OAuth2, Xbox, Minecraft, refresh)
    launch/            launch pipeline steps (auth patch, library overrides...)
    Meta*              version manifest and asset/library resolution
  modplatform/         Modrinth / CurseForge / Technic integrations
  ui/                  widgets, pages, dialogs, themes
    themes/            built-in theme implementations
  updater/             update checking and installation
libraries/
  launcher/            Java bootstrap jar (javac at build time)
  libnbtplusplus/      NBT library (submodule)
program_info/          branding, icons, desktop/metainfo, NSIS installer
tests/                 Qt Test suites
```

## 3. Data locations

AstoCraft never reuses Prism/Freesm directories implicitly. Because the Qt
application/organization name is `AstoCraft`, the launcher uses a dedicated
data directory (Qt's `AppDataLocation` parent):

- Linux: `~/.local/share/AstoCraft`
- Windows: `%APPDATA%\AstoCraft`
- macOS: `~/Library/Application Support/AstoCraft`

The configuration file `astocraft.cfg` and the instances live inside that
directory (the launcher changes its working directory there at startup).
`ASTOCRAFT_DATA_DIR` or `--dir` overrides the location. A portable mode is
available by placing `portable.txt` next to the executable. Importing
Prism/Freesm instances copies them into AstoCraft; the originals are never
modified.

## 4. Fork model and upstream policy

```
origin           https://github.com/AstolfoHC/AstoCraft
upstream-prism   https://github.com/PrismLauncher/PrismLauncher
upstream-freesm  https://github.com/FreesmTeam/FreesmLauncher
```

Rules:

- Upstream code is never blindly merged. Fixes are cherry-picked, reviewed and
  adapted.
- AstoCraft-specific changes are kept small and cohesive so they can be
  rebased.
- Significant divergences are recorded in this document.
- Attribution and SPDX headers are never stripped.

## 5. Account manager

See [ACCOUNT_MANAGER.md](ACCOUNT_MANAGER.md). Summary:

- `MinecraftAccount` owns a validated `AuthSession`; Microsoft tokens are
  persisted through `CredentialStore` (OS keychain), never in plaintext.
- The Microsoft device-code flow is a chain of `AuthStep`s (OAuth2, Xbox,
  XSTS, Minecraft services, entitlements, profile).
- Offline profiles are explicit, labelled `offline`, and never receive a
  Microsoft session; the launch path honours them without requiring an
  owning Microsoft account (ported from Freesm Launcher).

## 6. Configuration

- `astocraft.cfg` (QSettings INI) holds non-sensitive preferences.
- Account files hold metadata only; secrets go to the credential store.
- `ConfigMigration` upgrades older configuration layouts on startup.
- Versioning: the configuration carries a schema version; migrations are
  idempotent and never delete user data.

## 7. Theming

- `ThemeManager` loads built-in themes and user themes at runtime.
- Built-in: **AstoCraft Dark** (`astocraft`) and **AstoCraft Light**
  (`astocraft_light`), plus upstream-compatible themes.
- Theme change applies without restart where Qt allows it.
- The visual language: black background, charcoal panels, crimson accents,
  light grey text, subtle Y2K details.

## 8. Packaging

- Linux: tar.gz, AppImage, .deb, Flatpak.
- Windows: NSIS installer and portable ZIP.
- macOS: DMG/ZIP, signed and notarized only when credentials exist.

## 9. Updates

`Updater` checks GitHub Releases for the configured channel:

- **stable** — versioned `v*` releases;
- **development** — pre-releases/development builds.

The update is presented to the user with release notes and checksums. AstoCraft
never executes an unverified package and never replaces its own binaries
silently.
