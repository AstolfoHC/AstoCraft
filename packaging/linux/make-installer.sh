#!/usr/bin/env bash
# Builds the single-file self-extracting installer:
#   dist/AstoCraft-<version>-install.sh
#
# Usage:
#   packaging/linux/make-installer.sh \
#     --bundle dist/AstoCraft-0.1.0-Linux-x86_64.tar.gz \
#     --output dist/AstoCraft-0.1.0-install.sh
#
# The bundle must be the portable archive produced by
# scripts/package-linux-portable.sh (it contains the AstoCraft-*.AppDir tree).
set -euo pipefail

BUNDLE=""
OUTPUT=""

while [ $# -gt 0 ]; do
    case "$1" in
        --bundle) BUNDLE="$2"; shift 2 ;;
        --output) OUTPUT="$2"; shift 2 ;;
        -h|--help) sed -n '2,12p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) echo "Unknown option: $1" >&2; exit 2 ;;
    esac
done

[ -f "$BUNDLE" ] || { echo "error: --bundle must be an existing tarball" >&2; exit 2; }
[ -n "$OUTPUT" ] || { echo "error: --output is required" >&2; exit 2; }

HEADER="$(dirname "$0")/installer-header.sh"
[ -f "$HEADER" ] || { echo "error: $HEADER not found" >&2; exit 2; }

mkdir -p "$(dirname "$OUTPUT")"
cat "$HEADER" "$BUNDLE" > "$OUTPUT"
chmod +x "$OUTPUT"
echo "Created $OUTPUT ($(du -h "$OUTPUT" | cut -f1))"
