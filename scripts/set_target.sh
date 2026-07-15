#!/usr/bin/env sh
# Set ESP-IDF chip target to classic ESP32 (WROOM-32 DevKit).
# Usage: ./scripts/set_target.sh [esp32]
set -eu

SCRIPT_DIR="$(CDPATH= cd -- "$(dirname "$0")" && pwd)"
# shellcheck disable=SC1091
. "$SCRIPT_DIR/lib/common.sh"

TARGET="${1:-esp32}"

case "$TARGET" in
    esp32) ;;
    *)
        echo "DhartiSense firmware pins (GPIO34/35) target classic ESP32." >&2
        echo "Use: ./scripts/set_target.sh esp32" >&2
        echo "Other targets (esp32s3, etc.) need a new pin map — not drop-in." >&2
        exit 1
        ;;
esac

dhartisense_source_idf
dhartisense_cd_firmware

idf.py set-target "$TARGET"
echo "Target set to $TARGET"
