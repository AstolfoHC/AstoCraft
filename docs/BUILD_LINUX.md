# Building AstoCraft on Linux

Supported target: Linux x86_64 (ARM64 best effort).

## Dependencies

Debian/Ubuntu (Qt 6.8+ required):

```bash
sudo apt install build-essential cmake ninja-build git openjdk-17-jdk-headless \
  qt6-base-dev qt6-5compat-dev qt6-networkauth-dev libqt6svg6-dev \
  libgl-dev libarchive-dev libqrencode-dev libtomlplusplus-dev libcmark-dev \
  extra-cmake-modules zlib1g-dev pkg-config \
  libsecret-1-dev libxkbcommon-dev
```

Fedora:

```bash
sudo dnf install gcc-c++ cmake ninja-build git java-17-openjdk-devel \
  qt6-qtbase-devel qt6-qt5compat-devel qt6-qtnetworkauth-devel \
  libarchive-devel qrencode-devel tomlplusplus-devel cmark-devel \
  extra-cmake-modules zlib-devel libsecret-devel
```

Arch Linux:

```bash
sudo pacman -S base-devel cmake ninja git jdk17-openjdk \
  qt6-base qt6-5compat qt6-networkauth libarchive qrencode \
  tomlplusplus cmark extra-cmake-modules zlib libsecret
```

## Build

```bash
git clone https://github.com/AstolfoHC/AstoCraft.git
cd AstoCraft
git submodule update --init --recursive
cmake -S . -B build -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX="$PWD/install"
cmake --build build
ctest --test-dir build --output-on-failure   # if tests are enabled
cmake --install build
```

Run:

```bash
./build/AstoCraft
```

## Optional features

- Feral GameMode: install `libgamemode-dev` and configure with
  `-DLauncher_ENABLE_GAMEMODE=ON` (auto-detected by default).
- CurseForge: requires your own API key:
  `-DLauncher_CURSEFORGE_API_KEY=...` (never commit it).
- Portable mode: create an empty `portable.txt` next to the executable.

## Portable bundle and AppImage

A self-contained bundle (Qt and all non-system libraries embedded) can be
built from an install tree:

```bash
scripts/package-linux-portable.sh \
  --install install \
  --qt-plugins "$(qtpaths6 --query QT_INSTALL_PLUGINS)" \
  --output dist \
  --version 0.1.0 \
  --appimage-runtime runtime-x86_64        # optional, enables the AppImage
```

The type-2 runtime is available from
`https://github.com/AppImage/type2-runtime/releases` (asset `runtime-x86_64`)
and `mksquashfs` from `squashfs-tools`.

Outputs in `dist/`:

- `AstoCraft-<version>-Linux-x86_64.AppImage` - single file, `chmod +x` and run
  (needs FUSE; without FUSE use `--appimage-extract-and-run`).
- `AstoCraft-<version>-Linux-x86_64.tar.gz` - extract and run `AppRun`.

The GLIBC and the OpenGL driver stack always come from the target system, as
recommended for AppImages. Distributions with a glibc older than the build
system's are not supported by the binary artifacts.

## Packaging

Installable formats (see `packaging/linux/README.md` for the full guide):

- **CachyOS / Arch**: `PKGBUILD` (pacman package `astocraft-bin`)
- **Debian / Ubuntu**: `.deb` from CPack
- **Any distribution**: AppImage or portable bundle
  (`scripts/package-linux-portable.sh`)

CI produces AppImage, `.deb` and `.tar.gz` artifacts. See
[CI_CD.md](CI_CD.md). AppImages need FUSE 2 or `--appimage-extract-and-run` on
systems without it.

## Troubleshooting

- **Qt not found**: set `-DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/gcc_64`.
- **Java not found**: install JDK 17 and ensure `javac` is on `PATH`.
- **Out-of-memory during linking**: reduce parallelism with `-j2`.
