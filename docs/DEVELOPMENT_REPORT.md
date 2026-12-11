# Development Report

Living record of AstoCraft development. Updated as work progresses.

## Current phase

Rebuild on the Prism Launcher base (per project owner decision), with the
Freesm Launcher offline-account feature ported on top, then AstoCraft branding,
credential hardening, docs and packaging re-applied.

## Completed work

- **Base decision**: Prism Launcher 12.0.0 `develop` is the implementation
  base. Freesm Launcher is kept as a reference remote for account features.
- **Offline profiles (from Freesm Launcher)**:
  - removed the "must own Minecraft" guard when adding an offline account;
  - `LaunchController` honours explicit offline launches and launches offline
    accounts directly when no account owns the game.
- **Branding**: identity (`AstoCraft`, `com.astolfo.astocraft`, binary
  `astocraft`), icon set, desktop entry, AppStream metadata, credits,
  documentation.
- **Themes**: AstoCraft Dark / AstoCraft Light as palette variants of Prism's
  Dark/Bright themes, registered at runtime and used by default.
- **Account security**: `CredentialStore` (libsecret / wincred / Keychain),
  sanitised `accounts.json`, plaintext-token migration, auth log redaction,
  unit test.
- **Packaging**: CPack (TGZ/DEB/ZIP/DMG) and the portable/AppImage script.
- **CI**: AstoCraft `build.yml`, `tests.yml`, `release.yml` with pinned
  actions.

## Verified results (Linux x86_64, local)

| Item | Result |
| --- | --- |
| Compilation | **Success**: `astocraft` and `LauncherTests` linked on the Prism base |
| Unit tests | **24/24 passed** (`ctest`, includes CredentialStore) |
| Startup | Launches with the offscreen platform; AstoCraft data dir and `astocraft.cfg` created |
| Themes | AstoCraft Dark and Light applied at runtime; screenshots in `docs/screenshots/` |
| Packaging | AppImage and portable tarball built; AppImage verified end-to-end with an empty environment |

## Known problems / limitations

- GitHub Actions workflows are authored but could not be executed locally.
- Windows/macOS builds are configured in CI but were not compiled in this
  session (Linux-only environment).
- Ely.by / custom auth servers are not included (Prism base).
- Inherited background/cat-pack artwork needs a license review.
- Nix packaging inherited from upstream still needs rebranding.
- The local build used a hand-assembled sysroot; local linker workarounds are
  not part of the project.

## Remaining tasks

- Validate CI on GitHub Actions (all platforms, all packaging formats).
- Produce AppImage, Flatpak, NSIS installer and DMG in CI.
- Validate the update manager against real AstoCraft releases.
- Publish v1.0.0 once all release requirements pass.
