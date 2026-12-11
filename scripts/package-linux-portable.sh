#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-only
#
# Builds a self-contained AstoCraft bundle for Linux x86_64 from an installed
# tree. The bundle embeds Qt and every non-system shared library, so it runs on
# any x86_64 distribution with a compatible glibc (no Qt installation needed).
#
# Usage:
#   scripts/package-linux-portable.sh \
#     --install install \
#     --qt-plugins /path/to/qt6/plugins \
#     --output dist \
#     --version 0.1.0 \
#     [--appimage-runtime runtime-x86_64] \
#     [--mksquashfs /path/to/mksquashfs] \
#     [--extra-lib-dir /path/to/more/libs]...
#
# With --appimage-runtime (and mksquashfs available) a type-2 AppImage is
# produced in addition to the portable tar.gz.
#
# The GLIBC, the OpenGL driver stack and the kernel interfaces are deliberately
# NOT bundled: they must come from the target system (AppImage guidelines).

set -euo pipefail

INSTALL_DIR=""
QT_PLUGINS=""
OUTPUT="dist"
VERSION="dev"
APPIMAGE_RUNTIME=""
MKSQUASHFS="$(command -v mksquashfs || true)"
EXTRA_LIB_DIRS=()

while [ $# -gt 0 ]; do
    case "$1" in
        --install) INSTALL_DIR="$2"; shift 2 ;;
        --qt-plugins) QT_PLUGINS="$2"; shift 2 ;;
        --output) OUTPUT="$2"; shift 2 ;;
        --version) VERSION="$2"; shift 2 ;;
        --appimage-runtime) APPIMAGE_RUNTIME="$2"; shift 2 ;;
        --mksquashfs) MKSQUASHFS="$2"; shift 2 ;;
        --extra-lib-dir) EXTRA_LIB_DIRS+=("$2"); shift 2 ;;
        -h|--help) sed -n '2,30p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) echo "Unknown option: $1" >&2; exit 2 ;;
    esac
done

if [ -z "$INSTALL_DIR" ] || [ ! -x "$INSTALL_DIR/bin/astocraft" ]; then
    echo "error: --install must point to an AstoCraft install tree (bin/astocraft)" >&2
    exit 2
fi
if [ -z "$QT_PLUGINS" ] || [ ! -d "$QT_PLUGINS" ]; then
    echo "error: --qt-plugins must point to the Qt 6 plugins directory" >&2
    exit 2
fi

# Extra search directories for dependency resolution (e.g. vendor plugin dirs).
if [ ${#EXTRA_LIB_DIRS[@]} -gt 0 ]; then
    extra="$(IFS=:; echo "${EXTRA_LIB_DIRS[*]}")"
    export LD_LIBRARY_PATH="${LD_LIBRARY_PATH:+$LD_LIBRARY_PATH:}$extra"
fi

BUNDLE_NAME="AstoCraft-${VERSION}-Linux-x86_64"
APPDIR="${OUTPUT}/${BUNDLE_NAME}.AppDir"
rm -rf "$APPDIR"
mkdir -p "$APPDIR/usr/lib" "$APPDIR/usr/plugins"
cp -a "$INSTALL_DIR/." "$APPDIR/"

# Normalise to the AppImage usr/ layout regardless of the install prefix.
mkdir -p "$APPDIR/usr"
for entry in bin share lib libexec; do
    if [ -e "$APPDIR/$entry" ] && [ ! -e "$APPDIR/usr/$entry" ]; then
        mv "$APPDIR/$entry" "$APPDIR/usr/$entry"
    fi
done

# Libraries provided by the target system (glibc, graphics driver stack).
is_system_library() {
    case "$1" in
        ld-linux*|linux-vdso*|libc.so.*|libm.so.*|libdl.so.*|libpthread.so.*|librt.so.*| \
        libresolv.so.*|libutil.so.*|libanl.so.*|libnss_*|libGL.so.*|libEGL.so.*|libGLX.so.*| \
        libOpenGL.so.*|libGLdispatch.so.*|libGLESv*.so.*|libdrm.so.*|libglapi.so.*| \
        libvulkan.so.*|libgcc_s.so.*)
            return 0 ;;
        *) return 1 ;;
    esac
}

# Collects the shared-library dependencies of one ELF file into the bundle.
bundle_deps_of() {
    local elf="$1"
    ldd "$elf" 2>/dev/null | while read -r name _ path _; do
        [ -n "${path:-}" ] && [ -e "$path" ] || continue
        case "$path" in /*) ;; *) continue ;; esac
        local base
        base="$(basename "$path")"
        is_system_library "$base" && continue
        [ -e "$APPDIR/usr/lib/$base" ] && continue
        cp -L "$path" "$APPDIR/usr/lib/$base"
    done || true
}

echo "==> Collecting dependencies"
bundle_deps_of "$APPDIR/usr/bin/astocraft"
while IFS= read -r -d '' plugin; do
    bundle_deps_of "$plugin"
done < <(find "$QT_PLUGINS" -name '*.so' -print0) || true

echo "==> Copying Qt plugins"
cp -a "$QT_PLUGINS/." "$APPDIR/usr/plugins/"

echo "==> Writing launcher"
cat > "$APPDIR/AppRun" <<'EOF'
#!/bin/sh
HERE="$(dirname "$(readlink -f "$0")")"
export LD_LIBRARY_PATH="$HERE/usr/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export QT_PLUGIN_PATH="$HERE/usr/plugins"
export QT_QPA_PLATFORM_PLUGIN_PATH="$HERE/usr/plugins/platforms"
exec "$HERE/usr/bin/astocraft" "$@"
EOF
chmod +x "$APPDIR/AppRun"

# AppImage metadata at the AppDir root.
cat > "$APPDIR/astocraft.desktop" <<'EOF'
[Desktop Entry]
Type=Application
Name=AstoCraft
Exec=astocraft
Icon=astocraft
Categories=Game;
Terminal=false
EOF
ICON_PNG="$APPDIR/usr/share/icons/hicolor/256x256/apps/com.astolfo.astocraft.png"
ICON_SVG="$APPDIR/usr/share/icons/hicolor/scalable/apps/com.astolfo.astocraft.svg"
if [ -f "$ICON_PNG" ]; then
    cp "$ICON_PNG" "$APPDIR/astocraft.png"
elif [ -f "$ICON_SVG" ] && command -v magick >/dev/null 2>&1; then
    magick "$ICON_SVG" -resize 256x256 "$APPDIR/astocraft.png"
fi
if [ -f "$ICON_SVG" ]; then
    cp "$ICON_SVG" "$APPDIR/astocraft.svg"
fi
if [ -f "$APPDIR/astocraft.png" ]; then
    ln -sf astocraft.png "$APPDIR/.DirIcon"
fi

echo "==> Creating portable archive"
tar -C "$OUTPUT" -czf "${OUTPUT}/${BUNDLE_NAME}.tar.gz" "$(basename "$APPDIR")"

if [ -n "$APPIMAGE_RUNTIME" ] && [ -f "$APPIMAGE_RUNTIME" ] && [ -n "$MKSQUASHFS" ] && [ -x "$MKSQUASHFS" ]; then
    echo "==> Creating AppImage"
    rm -f "$APPDIR/AppRun.squashfs"
    "$MKSQUASHFS" "$APPDIR" "$APPDIR/AppRun.squashfs" -noappend -comp zstd -quiet
    cat "$APPIMAGE_RUNTIME" "$APPDIR/AppRun.squashfs" > "${OUTPUT}/${BUNDLE_NAME}.AppImage"
    rm -f "$APPDIR/AppRun.squashfs"
    chmod +x "${OUTPUT}/${BUNDLE_NAME}.AppImage"
else
    echo "note: AppImage runtime or mksquashfs not provided; only the portable archive was built"
fi

echo "==> Done"
ls -la "$OUTPUT" | grep -E 'AppImage|tar.gz' || true
