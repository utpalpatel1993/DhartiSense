#!/usr/bin/env sh
# Build DhartiSense ESP32 firmware (idf.py build).
set -eu

SCRIPT_DIR="$(CDPATH= cd -- "$(dirname "$0")" && pwd)"
# shellcheck disable=SC1091
. "$SCRIPT_DIR/lib/common.sh"

dhartisense_source_idf
dhartisense_cd_firmware

# Ensure classic ESP32 target (WROOM-32 DevKit)
if [ ! -f sdkconfig ] && [ ! -f build/config/sdkconfig.json ]; then
    idf.py set-target esp32
fi

idf.py build
echo "Build OK → $FIRMWARE_DIR/build/dhartisense.bin"
