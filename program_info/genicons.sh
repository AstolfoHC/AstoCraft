#!/bin/bash
# Regenerates the AstoCraft branding icons from the master SVG.
# Requires ImageMagick 7 (`magick`).
set -euo pipefail

APPID="com.astolfo.astocraft"
BIN="astocraft"
SVG="${APPID}.svg"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

for s in 16 24 32 48 64 128 256 512; do
    magick "$SVG" -resize "${s}x${s}" "$TMP/icon_${s}.png"
done

# Windows ICO (multi-resolution)
magick "$TMP/icon_256.png" "$TMP/icon_128.png" "$TMP/icon_64.png" "$TMP/icon_48.png" \
    "$TMP/icon_32.png" "$TMP/icon_16.png" "${BIN}.ico"

# macOS ICNS
magick "$TMP/icon_512.png" "$TMP/icon_256.png" "$TMP/icon_128.png" \
    "$TMP/icon_32.png" "$TMP/icon_16.png" "${BIN}.icns"

# 256px PNG used by AppStream/metainfo
cp "$TMP/icon_256.png" "${APPID}_256.png"

# Copy into the icon theme used at runtime
cp "$SVG" "../launcher/resources/multimc/scalable/launcher.svg"

echo "Icons regenerated for ${APPID}."
