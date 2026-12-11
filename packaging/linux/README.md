# Installing AstoCraft on Linux

Installable formats are provided; use the one that matches your system.

## One-file installer (any distribution, no root)

`AstoCraft-<version>-install.sh` is a single self-extracting script:

```bash
chmod +x AstoCraft-0.1.0-install.sh
./AstoCraft-0.1.0-install.sh              # install for the current user
./AstoCraft-0.1.0-install.sh --system     # system-wide (/opt, /usr, uses sudo)
./AstoCraft-0.1.0-install.sh --uninstall  # remove it again
```

It installs the launcher, the `astocraft` command, the application-menu entry
and the icons. Regenerate it from a portable bundle with
`packaging/linux/make-installer.sh`.

## CachyOS / Arch Linux (recommended on CachyOS): pacman package

The `PKGBUILD` builds a real pacman package (`astocraft-bin`) that installs the
launcher under `/opt/astocraft`, a `/usr/bin/astocraft` launcher, the desktop
entry and icons. It integrates with the application menu and is removed
cleanly with `pacman -R astocraft-bin`.

```bash
# 1. Get the prebuilt bundle next to the PKGBUILD
cp /path/to/AstoCraft-0.1.0-Linux-x86_64.tar.gz packaging/linux/
cd packaging/linux

# 2. In the PKGBUILD, replace the release `source=` line with the local file:
#      source=("AstoCraft-0.1.0-Linux-x86_64.tar.gz")

# 3. Build and install (installs the dependencies, asks for sudo once)
makepkg -si
```

After the first GitHub release the PKGBUILD can fetch the archive itself
(`source=` already points at the release URL), and `sha256sums` should be
filled in with `makepkg -g`.

Uninstall: `sudo pacman -R astocraft-bin`.

Requirements: `base-devel`, `glibc`, `libglvnd` + your OpenGL driver (mesa for
most systems). Everything else (Qt, libarchive, ...) is embedded in the bundle.

## Debian / Ubuntu: .deb

```bash
sudo apt install ./astocraft_0.1.0_amd64.deb
```

Uninstall: `sudo apt remove astocraft`.

The package installs `/usr/bin/astocraft`, the desktop entry, metainfo and
icons. It declares the distribution Qt 6 runtime packages as dependencies.

## Any distribution: AppImage (no root)

```bash
chmod +x AstoCraft-0.1.0-Linux-x86_64.AppImage
./AstoCraft-0.1.0-Linux-x86_64.AppImage
```

No installation is needed. If FUSE is unavailable:
`--appimage-extract-and-run`.

## Any distribution: portable bundle

```bash
tar xzf AstoCraft-0.1.0-Linux-x86_64.tar.gz
./AstoCraft-0.1.0-Linux-x86_64.AppDir/AppRun
```

## Troubleshooting

Run the launcher from a terminal to see errors. The most common causes:

| Message | Fix |
| --- | --- |
| `error while loading shared libraries: libOpenGL.so.0` | install your OpenGL driver stack (`libglvnd`, `mesa`) |
| `GLIBC_2.xx not found` | your glibc is older than the build system's; build from source instead |
| AppImage does not start | missing FUSE: use `--appimage-extract-and-run` |
