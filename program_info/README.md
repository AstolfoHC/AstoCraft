# AstoCraft Program Info

Branding and platform metadata for AstoCraft:

- Application name, logo and icons (`com.astolfo.astocraft.svg` is the master
  artwork; `genicons.sh` regenerates ICO/ICNS/PNG with ImageMagick).
- Desktop entry, AppStream metainfo and MIME definitions.
- Windows installer script (`win_install.nsi.in`) and macOS icon bundle.

The CMake variables `Launcher_CommonName`, `Launcher_DisplayName`,
`Launcher_AppID`, `Launcher_Domain` and `Launcher_Git` in `CMakeLists.txt` are
the single source of truth for the application identity.

AstoCraft is an independent fork of Freesm Launcher (itself a Prism Launcher
fork) and is not endorsed by either upstream project.
