# AstoCraft packaging configuration (CPack)
#
# Generators are platform dependent:
#   Linux:   TGZ, DEB
#   Windows: ZIP (NSIS installer is produced from program_info/win_install.nsi)
#   macOS:   DragNDrop (DMG), ZIP
#
# The install rules in launcher/CMakeLists.txt define the payload.

set(CPACK_PACKAGE_NAME "AstoCraft")
set(CPACK_PACKAGE_VENDOR "AstoCraft Contributors")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Minecraft launcher with instance management, modpack support and a secure account manager")
set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/AstolfoHC/AstoCraft")
set(CPACK_PACKAGE_CONTACT "AstoCraft Maintainers <astolfo@astolfodev.com>")
set(CPACK_PACKAGE_VERSION "${Launcher_VERSION_NAME}")
set(CPACK_PACKAGE_VERSION_MAJOR "${Launcher_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${Launcher_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${Launcher_VERSION_PATCH}")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_LIST_DIR}/../LICENSE")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "AstoCraft")

if(WIN32)
    set(CPACK_GENERATOR "ZIP")
    set(CPACK_PACKAGE_FILE_NAME "AstoCraft-${Launcher_VERSION_NAME}-Windows-x86_64")
elseif(APPLE)
    set(CPACK_GENERATOR "DragNDrop;ZIP")
    set(CPACK_PACKAGE_FILE_NAME "AstoCraft-${Launcher_VERSION_NAME}-macOS-${CMAKE_OSX_ARCHITECTURES}")
    set(CPACK_DMG_VOLUME_NAME "AstoCraft")
else()
    set(CPACK_GENERATOR "TGZ;DEB")
    set(CPACK_PACKAGE_FILE_NAME "AstoCraft-${Launcher_VERSION_NAME}-Linux-x86_64")

    # Debian package metadata
    set(CPACK_DEBIAN_PACKAGE_NAME "astocraft")
    set(CPACK_DEBIAN_PACKAGE_SECTION "games")
    set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
    set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
    # Runtime libraries; exact names differ between distributions, which is
    # why release packages are also shipped as a self-contained tar.gz and
    # AppImage.
    set(CPACK_DEBIAN_PACKAGE_DEPENDS "libc6, libstdc++6, libgcc-s1, zlib1g, libarchive13, libcmark0.30.2, libqrencode4, libssl3, libqt6core6, libqt6gui6, libqt6widgets6, libqt6network6, libqt6concurrent6, libqt6xml6, libqt6networkauth6, libqt6dbus6, libqt6opengl6, libqt6core5compat6")
endif()

set(CPACK_THREADS 2)
include(CPack)
