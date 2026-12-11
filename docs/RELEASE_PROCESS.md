# Release Process

## Versioning

AstoCraft uses [Semantic Versioning](https://semver.org/): `MAJOR.MINOR.PATCH`.

- The version is defined once in `CMakeLists.txt`
  (`Launcher_VERSION_MAJOR/MINOR/PATCH`).
- Git tags are `v<version>` (`v0.1.0`).
- A release tag that does not match the CMake version is rejected by CI.
- Development builds from `develop` are never tagged as stable releases.

## Channels

| Channel | Source | Notes |
| --- | --- | --- |
| Stable | tagged `v*` releases | tested packages, recommended |
| Development | `develop` builds / pre-releases | unstable, clearly marked |

The update manager (`Updater`) reads GitHub Releases and respects the channel
selected in Settings. Pre-releases are only offered on the development channel.

## Pre-release checklist

1. All changes merged into `develop`; CI green on all supported platforms.
2. `CHANGELOG.md` updated (`## [x.y.z]` section with the release date).
3. `CMakeLists.txt` version bumped.
4. `ctest` passes locally and in CI.
5. Manual smoke test on Linux and Windows: start, create instance, launch
   vanilla, add an account (Microsoft if available; offline at minimum),
   switch theme, check update dialog.
6. No secrets, tokens or build artifacts in `git status`.
7. `docs/UPSTREAM_AUDIT.md` / architecture notes updated for significant
   upstream divergence.

## Publishing

```bash
git checkout develop
git pull --ff-only
git tag -s v0.1.0 -m "AstoCraft 0.1.0"
git push origin v0.1.0
```

The tag triggers `release.yml`:

1. Validate tag == CMake version.
2. Build all platforms (`build.yml`, Release).
3. Run tests (Linux).
4. Package artifacts and compute SHA-256 checksums.
5. Create a **draft** GitHub release with notes from `CHANGELOG.md`.

A maintainer then downloads the artifacts, validates them manually
(install + launch), and publishes the draft. **Never publish a release when a
platform build failed.**

## Signing

- Windows: configure `WINDOWS_CERTIFICATE` / `WINDOWS_CERTIFICATE_PASSWORD`.
- macOS: configure `MACOS_CERTIFICATE`, `MACOS_CERTIFICATE_PASSWORD`,
  `MACOS_SIGNING_IDENTITY`, `MACOS_NOTARY_*`.
- Without secrets, artifacts are clearly marked unsigned development builds.

## Update verification

Each release ships `SHA256SUMS.txt`. The updater verifies the checksum of a
downloaded artifact before offering to run it, and never replaces the running
binary automatically: the user installs the package manually or via the
platform installer.
