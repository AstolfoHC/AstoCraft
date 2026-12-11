# AstoCraft — Upstream Technical Audit (Phase 1)

Status: complete
Date: 2026-12-10
Author: AstoCraft maintainers

This report audits the two upstream projects AstoCraft is built on, selects the
implementation base, and records the technical decisions taken for the fork.

## 1. Upstream state at audit time

| Project | Branch | Commit | Date | Version |
| --- | --- | --- | --- | --- |
| Prism Launcher | `develop` | `a50dee43c98e9de5cc7419ed6c2af6fcbac9a3b0` | 2026-12-10 | 12.0.0 |
| Freesm Launcher | `develop` | `d5f0189003d0e3894c903a1ba267f722b5d6f5f1` | 2026-12-08 | 3.0.0 (Prism 12.0.0 base) |

Both upstreams are active and fast-moving. AstoCraft therefore tracks upstream
through Git remotes (`upstream-prism`, `upstream-freesm`) instead of vendoring a
snapshot without provenance.

## 2. Base decision

Both upstreams were audited. Freesm Launcher is a direct fork of Prism
Launcher 12.0.0; the account work is the main functional difference.

**Decision (project owner): use Prism Launcher as the implementation base**,
and port only the offline-account feature from Freesm Launcher:

- `AccountListPage`: no "must own Minecraft" guard before adding an offline
  profile.
- `LaunchController::decideLaunchMode()`: honour explicit offline launches and
  launch offline accounts directly when no account owns the game.

Freesm's Ely.by / custom authlib-injector account support is **not** ported;
AstoCraft supports Microsoft and offline accounts. Prism remains the upstream
remote (`upstream-prism`), Freesm is kept as a reference remote
(`upstream-freesm`) for cherry-picking account fixes.

## 3. Architectural differences between Prism and Freesm

A tree diff (`diff -rq`, excluding `.git`) shows ~500 differing files. The
significant categories are:

- **Accounts/authentication** (the main functional difference):
  - `launcher/minecraft/auth/AuthFlow.{h,cpp}`: provider table for MSA, Ely.by
    and custom servers.
  - `launcher/minecraft/auth/OAuth2ServerInfo.h`: provider description
    (display name, client id, scopes, authorization/token/device URLs).
  - `launcher/minecraft/auth/steps/OAuth2AuthCodeStep.*` and
    `OAuth2DeviceAuthStep.*`: generic OAuth2 steps replacing MSA-only steps.
  - `launcher/minecraft/auth/AccountIdentifier.{h,cpp}`: account identity
    (profile id + type `msa`/`elyby`/`custom`/`offline` + auth URL).
  - `launcher/minecraft/auth/AuthSession.h`: adds authlib-injector fields.
  - `launcher/ui/dialogs/EditAccountDialog.*`: account editing.
  - `launcher/ConfigMigration.cpp`: config migration helper.
- **Branding**: `program_info/*`, `buildconfig/*`, resource names, theme assets.
- **Theming/UI polish**: Fluent-style icon sets, dark/light themes, cat packs,
  animated effects, instance view changes, Discord rich presence.
- **CI/packaging**: split platform workflows (`linux.yml`, `windows.yml`,
  `macos.yml`), Containerfile, Cachix, commitlint.
- **Version metadata**: Freesm versions independently (3.0.0) on top of Prism
  12.0.0.

## 4. Reusable components

Kept as-is from the base, with branding changes only:

- Minecraft version manifest, asset and library download/verification.
- Instance management (create/delete/duplicate/import/export, per-instance
  Java, memory, JVM args, worlds, screenshots, logs).
- Modloader installation (Fabric, Forge, NeoForge, Quilt).
- Modrinth/CurseForge modpack integration paths.
- Java detection/downloader.
- Account framework (MSA device flow, token refresh, offline profiles).

## 5. Authentication architecture (base)

- **Microsoft**: OAuth2 device-code flow against
  `login.microsoftonline.com/consumers`, Xbox Live authorization, XSTS,
  Minecraft services entitlement/profile lookup, refresh-token persistence.
- **Ely.by** (Freesm only, not ported): OAuth2 against `account.ely.by`.
- **Custom** (Freesm only, not ported): arbitrary authlib-injector auth server URL.
- **Offline**: local profile, explicitly typed as `offline`, never presented as
  an authenticated Microsoft session.

Tokens are stored by the base account storage layer in `accounts.json`. The
upstream code does **not** use the platform credential store; AstoCraft adds
`CredentialStore` (libsecret / Windows Credential Manager / macOS Keychain) and
keeps only non-secret metadata in `accounts.json`. No tokens are written to
logs (auth payload logging is redacted).

## 6. Build dependencies

- CMake >= 3.25, C++23, C11.
- Qt 6.8+ (Widgets, Network, Concurrency, Core5Compat, Gui, Test,
  NetworkAuth, ImageFormats; DBus on Linux).
- vcpkg manifest: cmark, extra-cmake-modules (host), libarchive
  (bzip2/lz4/lzma/lzo/zstd), libqrencode, tomlplusplus, zlib.
- Submodules: `libraries/libnbtplusplus`, `cmake/vcpkg`.
- Optional Linux: Feral GameMode (auto-detected).
- Compiler: GCC 13+/Clang 17+/MSVC 2022+ recommended for C++23 support.

## 7. Licensing

- AstoCraft base code: **GPL-3.0-only** (Prism and Freesm are GPL-3.0).
- Parts inherited from MultiMC are Apache-2.0; the notices in `COPYING.md`
  must be preserved.
- Third-party libraries keep their own licenses (Qt LGPL/GPL exception,
  libnbtplusplus LGPL-3.0, libarchive BSD, cmark BSD-2, libqrencode LGPL-2.1,
  tomlplusplus MIT, zlib zlib license).
- AstoCraft documentation and original artwork: GPL-3.0-only unless noted.

## 8. Platform compatibility

Upstream CI targets Linux x86_64 (and aarch64 on Freesm), Windows MSVC and
MinGW-w64, macOS Intel and Apple Silicon. AstoCraft's first supported targets
are Linux x86_64 and Windows x86_64, with macOS build jobs prepared but
unsigned until signing credentials exist.

## 9. Inherited identifiers and API keys

Public, non-secret identifiers inherited from upstream:

- Microsoft OAuth client ID (public application identifier).
- Imgur client ID (public).
- Discord application ID (public).
- Ely.by client id string.

Credentials that should not be inherited silently:

- CurseForge API key. AstoCraft defaults it to empty and exposes
  `-DLauncher_CURSEFORGE_API_KEY=...` so a project-specific key can be supplied
  without committing it. Modrinth integration is unaffected.

## 10. Required modifications for AstoCraft

1. Branding: application name, executable, app id `com.astolfo.astocraft`,
   icons, desktop/metainfo metadata, about dialog, resource names.
2. Dedicated data directory (`AstoCraft`) and config file (`astocraft.cfg`).
3. AstoCraft Dark / AstoCraft Light themes with crimson accents.
4. Project URLs (GitHub), news feed (GitHub releases atom), login callback.
5. New AstoCraft CI (build, tests, release) with pinned actions.
6. Documentation and repository meta files.
7. Continuous rebase/cherry-pick policy against upstreams.

## 11. Known technical risks

- **Upstream drift**: Prism/Freesm move quickly; rebases can conflict,
  especially in auth and UI files.
- **Service dependencies**: authentication depends on Microsoft, Ely.by,
  Xbox and Mojang services; modpack browsing depends on Modrinth/CurseForge.
- **Inherited meta URL**: AstoCraft does not yet host its own launcher meta
  service; the inherited Prism-compatible default is documented and
  user-overridable.
- **No code signing yet**: Windows/macOS artifacts are unsigned development
  builds until certificates are provided.
- **Qt version matrix**: Ubuntu CI uses the latest Qt 6.x available; users on
  older distros may need newer Qt than their distribution ships.
- **Build reproducibility**: vcpkg binary caching is required for practical CI
  times.
