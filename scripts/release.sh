#!/usr/bin/env sh
set -eu

ROOT_DIR="$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)"
FIRMWARE_DIR="$ROOT_DIR/firmware"
DIST_DIR="$ROOT_DIR/dist"
VERSION="0.1.0"

"$ROOT_DIR/scripts/build.sh"

BUILD_DIR="$FIRMWARE_DIR/build"
if [ ! -d "$BUILD_DIR" ]; then
    echo "Build directory not found: $BUILD_DIR" >&2
    exit 1
fi

mkdir -p "$DIST_DIR"

for artifact in dhartisense.bin dhartisense.elf bootloader/bootloader.bin partition_table/partition-table.bin; do
    src="$BUILD_DIR/$artifact"
    if [ -f "$src" ]; then
        base="$(basename "$artifact")"
        dest="$DIST_DIR/dhartisense-${VERSION}-${base}"
        cp "$src" "$dest"
        echo "Wrote $dest"
    fi
done

echo "Release artifacts in $DIST_DIR"
