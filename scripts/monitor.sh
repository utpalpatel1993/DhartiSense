#!/usr/bin/env sh
# Open serial monitor for DhartiSense ESP32.
# Usage: ./scripts/monitor.sh [/dev/cu.usbserial-XXXX]
# Exit monitor: Ctrl+]
set -eu

SCRIPT_DIR="$(CDPATH= cd -- "$(dirname "$0")" && pwd)"
# shellcheck disable=SC1091
. "$SCRIPT_DIR/lib/common.sh"

dhartisense_source_idf
PORT_RESOLVED="$(dhartisense_resolve_port "${1:-}")"
dhartisense_cd_firmware

echo "Monitor on $PORT_RESOLVED (Ctrl+] to exit) ..."
idf.py -p "$PORT_RESOLVED" monitor
