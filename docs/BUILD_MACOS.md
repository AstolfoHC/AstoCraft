# Building AstoCraft on macOS

Supported targets: Intel (x86_64) and Apple Silicon (arm64). Requires macOS 13+
and Xcode command line tools.

## Dependencies (Homebrew)

```bash
brew install cmake ninja git qt openjdk@17 cmark libqrencode tomlplusplus \
  libarchive zlib
```

vcpkg is also supported through the `vcpkg.json` manifest, matching CI.

## Build

```bash
git clone https://github.com/AstolfoHC/AstoCraft.git
cd AstoCraft
git submodule update --init --recursive
cmake -S . -B build -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_PREFIX_PATH="$(brew --prefix qt)" \
  -DLauncher_BUILD_PLATFORM=macOS
cmake --build build
```

The output bundle is `build/AstoCraft.app`.

## Architecture

Build natively on each runner:

- Intel: `macos-13` (x86_64).
- Apple Silicon: `macos-14`/`macos-latest` (arm64).

Universal binaries are possible with `-DCMAKE_OSX_ARCHITECTURES="x86_64;arm64"`
but are not the default; each architecture is released separately.

## Signing and notarization

Unsigned development builds are clearly marked as such. Release builds are
signed and notarized only when these secrets are configured:

- `MACOS_CERTIFICATE` (base64 `.p12`), `MACOS_CERTIFICATE_PASSWORD`
- `MACOS_SIGNING_IDENTITY`
- `MACOS_NOTARY_APPLE_ID`, `MACOS_NOTARY_TEAM_ID`, `MACOS_NOTARY_PASSWORD`

Without them, CI produces unsigned DMGs/ZIPs that macOS Gatekeeper will warn
about (right-click → Open).
