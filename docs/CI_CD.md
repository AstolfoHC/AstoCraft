# CI/CD

All automation lives in `.github/workflows/`:

| Workflow | Trigger | Purpose |
| --- | --- | --- |
| `build.yml` | push to `develop`/`main`, PR, dispatch, release | compile all platforms, run Linux tests, upload install trees |
| `tests.yml` | push, PR, dispatch | Debug build with `BUILD_TESTING=ON`, `ctest`, JUnit results |
| `release.yml` | `v*` tags, dispatch with a tag | validate version, build, checksum, publish GitHub release |

## Build matrix

| Runner | Target | Qt | vcpkg triplet |
| --- | --- | --- | --- |
| `ubuntu-24.04` | Linux x86_64 | 6.8.3 | `x64-linux` |
| `ubuntu-24.04-arm` | Linux arm64 (best effort) | 6.8.3 | `arm64-linux` |
| `windows-2022` | Windows x86_64 (MSVC) | 6.8.3 | `x64-windows` |
| `macos-15-intel` | macOS Intel | 6.8.3 | `x64-osx` |
| `macos-15` | macOS Apple Silicon | 6.8.3 | `arm64-osx` |

Dependency sources:

- Qt: `jurplel/install-qt-action` with `qt5compat`, `qtimageformats`,
  `qtnetworkauth` modules.
- Third-party C/C++ libs: vcpkg manifest (`vcpkg.json`) from the pinned
  `cmake/vcpkg` submodule.
- Java 17: `actions/setup-java` (Temurin).
- Linux/macOS system tools: apt/brew (`ninja`, `extra-cmake-modules`, XCB
  cursor, OpenGL, libsecret).

## Security rules

- Workflows have minimal permissions (`contents: read` by default; the
  release job alone gets `contents: write`).
- Every third-party action is pinned to a full commit SHA with a version
  comment.
- No signing keys, API keys or tokens are committed. Release signing uses
  repository secrets only and is skipped when they are absent.
- Pull request workflows never receive release secrets.

## Caching

- Qt installation cache (install-qt-action).
- vcpkg downloads and `build/vcpkg_installed` keyed by `vcpkg.json` hash.

## Artifacts

Each platform job uploads its `install/` tree as `AstoCraft-<platform>` plus
`build-log-<platform>` (always, even on failure). The Linux job additionally
runs `scripts/package-linux-portable.sh` and uploads
`AstoCraft-Linux-packages` containing:

- `AstoCraft-<version>-Linux-x86_64.AppImage` (self-contained, type 2),
- `AstoCraft-<version>-Linux-x86_64.tar.gz` (portable bundle with `AppRun`).

The release workflow turns the install trees into
`AstoCraft-<platform>-<version>.tar.gz`, keeps the pre-built Linux packages,
generates `SHA256SUMS.txt` and creates a **draft** GitHub release with the
changelog excerpt as notes.

## Limitations

- CI configuration cannot be executed locally; it is validated by YAML
  parsing and review, and must be validated on GitHub Actions before a stable
  release.
- Windows/macOS packaging (NSIS installer, DMG) and code signing are wired
  into the build tree but produce unsigned artifacts until credentials exist.
- Linux ARM64 is best effort and may be dropped from the matrix if a
  dependency fails to build.
