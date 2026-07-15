#!/usr/bin/env sh
# Flash DhartiSense firmware to ESP32.
# Usage: ./scripts/flash.sh [/dev/cu.usbserial-XXXX]
#    or: PORT=/dev/cu.usbserial-XXXX ./scripts/flash.sh
set -eu

SCRIPT_DIR="$(CDPATH= cd -- "$(dirname "$0")" && pwd)"
# shellcheck disable=SC1091
. "$SCRIPT_DIR/lib/common.sh"

dhartisense_source_idf
PORT_RESOLVED="$(dhartisense_resolve_port "${1:-}")"
dhartisense_cd_firmware

echo "Flashing on $PORT_RESOLVED ..."
idf.py -p "$PORT_RESOLVED" flash
echo "Flash complete."
