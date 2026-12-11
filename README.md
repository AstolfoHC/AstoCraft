<div align="center">

<img width="160" height="160" src="program_info/com.astolfo.astocraft.svg" alt="AstoCraft logo">

<h1>AstoCraft</h1>

**An independent Minecraft launcher with a crimson-on-black identity.**

</div>

AstoCraft is a free and open-source Minecraft launcher for Windows, Linux and
macOS. It manages isolated game instances, installs vanilla and modded
Minecraft, launches the game with the right Java runtime, and manages
Microsoft and clearly-labelled offline accounts.

AstoCraft is an **independent fork** of
[Prism Launcher](https://github.com/PrismLauncher/PrismLauncher) (which itself
descends from PolyMC and MultiMC), with offline-profile support ported from
[Freesm Launcher](https://github.com/FreesmTeam/FreesmLauncher). AstoCraft is
**not** an official Prism Launcher or Freesm Launcher product and is not
endorsed by either project. See [Attribution](#attribution).

## Screenshots

| AstoCraft Dark | AstoCraft Light |
| --- | --- |
| ![AstoCraft Dark](docs/screenshots/main-window-dark.png) | ![AstoCraft Light](docs/screenshots/main-window-light.png) |

Screenshots are captured from the real application on a headless build with
the `ASTOCRAFT_SCREENSHOT` developer utility (see `docs/ARCHITECTURE.md`).

## Features

- **Instances**: create, duplicate, import, export and delete isolated
  instances, each with its own Java, memory, JVM arguments, worlds,
  screenshots and logs.
- **Minecraft versions**: releases, snapshots and historical versions from the
  official Mojang manifests, with asset and library verification.
- **Mod loaders**: Fabric, Forge, NeoForge and Quilt.
- **Modpacks**: Modrinth, CurseForge (with your own API key) and archive
  import/export.
- **Accounts**:
  - Microsoft accounts with the official OAuth device flow, entitlement and
    profile validation, refresh-token renewal and multiple saved accounts;
  - clearly-labelled offline profiles that work without a Microsoft account
    (ported from Freesm Launcher), usable for local testing and offline play.
- **Secure storage**: account tokens go to the operating system credential
  store, never to logs or plaintext config files.
- **AstoCraft themes**: AstoCraft Dark and AstoCraft Light, switchable at
  runtime.
- **Updates**: stable and development channels backed by GitHub Releases.

## Supported platforms

| Platform | Architecture | Status |
| --- | --- | --- |
| Linux | x86_64 | Primary target |
| Windows | x86_64 | Primary target |
| macOS | Intel / Apple Silicon | Built in CI, unsigned until signing credentials are configured |
| Linux | ARM64 | Best effort, only when all dependencies support it |

## Installation

Download the latest package for your platform from the
[Releases](https://github.com/AstolfoHC/AstoCraft/releases) page:

- Windows: `AstoCraft-Windows-x86_64-Setup.exe` or the portable ZIP.
- Linux: AppImage, `.deb`, `.tar.gz` or Flatpak.
- macOS: DMG or ZIP.

Development builds are published separately and are **not** stable releases.
AstoCraft will never install an update silently.

## Building from source

Requirements: CMake 3.25+, C++23 compiler, Qt 6.8+, Ninja or Make, Java 17
(for the launcher bootstrap jar), and Git submodules.

```bash
git clone https://github.com/AstolfoHC/AstoCraft.git
cd AstoCraft
git submodule update --init --recursive
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Platform guides: [Linux](docs/BUILD_LINUX.md) · [Windows](docs/BUILD_WINDOWS.md) ·
[macOS](docs/BUILD_MACOS.md). Architecture notes live in
[docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Project structure

```
launcher/        C++/Qt launcher application
libraries/       bundled libraries (libnbtplusplus, launcher bootstrap)
program_info/    branding, desktop files, installer scripts
tests/           automated tests
docs/            architecture, build, CI/CD and process documentation
.github/         build, test and release workflows
```

## Roadmap

- [x] Upstream audit and base selection
- [x] AstoCraft repository and upstream remotes
- [ ] AstoCraft branding and themes
- [ ] Account manager hardening
- [ ] Cross-platform packaging
- [ ] Update manager (stable/development channels)
- [ ] v1.0.0 release

## Contributing

Read [CONTRIBUTING.md](CONTRIBUTING.md) and the
[Code of Conduct](CODE_OF_CONDUCT.md). Security issues: see
[SECURITY.md](SECURITY.md).

## License

AstoCraft is licensed under the **GNU General Public License v3.0 only**
(`GPL-3.0-only`). See [LICENSE](LICENSE) and [COPYING.md](COPYING.md)
for third-party notices.

## Attribution

AstoCraft would not exist without its upstream projects:

- **Prism Launcher** and its contributors (GPL-3.0), itself derived from
  **PolyMC** and **MultiMC** (parts Apache-2.0).
- **Freesm Launcher** and its contributors (GPL-3.0), whose offline-account
  work inspired AstoCraft's offline-profile support.
- Qt, libnbtplusplus, libarchive, cmark, libqrencode, tomlplusplus, zlib and the
  other libraries listed in [COPYING.md](COPYING.md).

All upstream copyright notices are preserved in the source tree.
