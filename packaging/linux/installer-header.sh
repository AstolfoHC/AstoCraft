#!/usr/bin/env bash
# AstoCraft installer for Linux (self-extracting).
#
# Usage:
#   ./AstoCraft-<version>-install.sh             install for the current user
#   ./AstoCraft-<version>-install.sh --system    install system-wide (uses sudo)
#   ./AstoCraft-<version>-install.sh --uninstall remove it again
#
# Installs the launcher, the `astocraft` command, the application menu entry
# and the icons. Everything is self-contained: no dependencies besides glibc
# and your OpenGL driver.
set -euo pipefail

APP_ID="com.astolfo.astocraft"
APP_NAME="AstoCraft"
VERSION="0.1.0"
APPDIR_NAME="AstoCraft-0.1.0-Linux-x86_64.AppDir"

MODE="user"
ACTION="install"
for arg in "$@"; do
    case "$arg" in
        --system) MODE="system" ;;
        --uninstall) ACTION="uninstall" ;;
        -h|--help) sed -n '2,11p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) echo "Unknown option: $arg (try --help)" >&2; exit 2 ;;
    esac
done

if [ "$MODE" = "system" ]; then
    SUDO="sudo"
    INSTALL_DIR="/opt/astocraft"
    BIN_DIR="/usr/bin"
    APPLICATIONS_DIR="/usr/share/applications"
    ICON_DIR_256="/usr/share/icons/hicolor/256x256/apps"
    ICON_DIR_SVG="/usr/share/icons/hicolor/scalable/apps"
else
    SUDO=""
    DATA_HOME="${XDG_DATA_HOME:-$HOME/.local/share}"
    INSTALL_DIR="$DATA_HOME/astocraft"
    BIN_DIR="${XDG_BIN_HOME:-$HOME/.local/bin}"
    APPLICATIONS_DIR="$DATA_HOME/applications"
    ICON_DIR_256="$DATA_HOME/icons/hicolor/256x256/apps"
    ICON_DIR_SVG="$DATA_HOME/icons/hicolor/scalable/apps"
fi

DESKTOP_FILE="$APPLICATIONS_DIR/$APP_ID.desktop"
ICON_ROOT="$(dirname "$(dirname "$ICON_DIR_256")")"

refresh_caches() {
    if command -v update-desktop-database >/dev/null 2>&1; then
        $SUDO update-desktop-database -q "$APPLICATIONS_DIR" || true
    fi
    if command -v gtk-update-icon-cache >/dev/null 2>&1; then
        $SUDO gtk-update-icon-cache -q -t -f "$ICON_ROOT" || true
    fi
}

if [ "$ACTION" = "uninstall" ]; then
    echo "Uninstalling $APP_NAME..."
    $SUDO rm -rf "$INSTALL_DIR" "$BIN_DIR/astocraft" "$DESKTOP_FILE" \
        "$ICON_DIR_256/$APP_ID.png" "$ICON_DIR_SVG/$APP_ID.svg"
    refresh_caches
    echo "$APP_NAME removed."
    exit 0
fi

# ---- extract the embedded payload ------------------------------------------
MARKER="__ASTOCRAFT_ARCHIVE_BELOW__"
LINE=$(grep -an "^$MARKER$" "$0" | head -n1 | cut -d: -f1)
if [ -z "$LINE" ]; then
    echo "Corrupted installer: no payload found." >&2
    exit 1
fi
TMP_ASTO=$(mktemp -d)
trap 'rm -rf "$TMP_ASTO"' EXIT
tail -n +"$((LINE + 1))" "$0" | tar xzf - -C "$TMP_ASTO"
if [ ! -d "$TMP_ASTO/$APPDIR_NAME" ]; then
    echo "Corrupted installer: unexpected payload." >&2
    exit 1
fi

echo "Installing $APP_NAME $VERSION..."
$SUDO mkdir -p "$INSTALL_DIR" "$BIN_DIR" "$APPLICATIONS_DIR" "$ICON_DIR_256" "$ICON_DIR_SVG"
$SUDO cp -a "$TMP_ASTO/$APPDIR_NAME/." "$INSTALL_DIR/"

# `astocraft` command
$SUDO tee "$BIN_DIR/astocraft" >/dev/null <<LAUNCHER
#!/bin/sh
exec "$INSTALL_DIR/AppRun" "\$@"
LAUNCHER
$SUDO chmod 755 "$BIN_DIR/astocraft"

# icons
if [ -f "$INSTALL_DIR/usr/share/icons/hicolor/256x256/apps/$APP_ID.png" ]; then
    $SUDO cp "$INSTALL_DIR/usr/share/icons/hicolor/256x256/apps/$APP_ID.png" "$ICON_DIR_256/$APP_ID.png"
fi
if [ -f "$INSTALL_DIR/usr/share/icons/hicolor/scalable/apps/$APP_ID.svg" ]; then
    $SUDO cp "$INSTALL_DIR/usr/share/icons/hicolor/scalable/apps/$APP_ID.svg" "$ICON_DIR_SVG/$APP_ID.svg"
fi

# application menu entry
$SUDO tee "$DESKTOP_FILE" >/dev/null <<DESKTOP
[Desktop Entry]
Type=Application
Name=$APP_NAME
Comment=Minecraft launcher with instance management and offline profiles
Exec=$BIN_DIR/astocraft %U
Icon=$APP_ID
Terminal=false
Categories=Game;ActionGame;AdventureGame;Simulation;
Keywords=game;minecraft;mc;
StartupWMClass=AstoCraft
MimeType=application/zip;application/x-modrinth-modpack+zip;x-scheme-handler/curseforge;x-scheme-handler/modrinth;x-scheme-handler/astocraft;
DESKTOP

refresh_caches

echo
echo "$APP_NAME $VERSION installed."
echo "  Command: astocraft   ($BIN_DIR/astocraft)"
echo "  Menu:    $APP_NAME"
echo "  Remove:  $0 --uninstall"
exit 0
__ASTOCRAFT_ARCHIVE_BELOW__
