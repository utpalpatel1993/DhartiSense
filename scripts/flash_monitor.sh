#!/usr/bin/env sh
# Build (if needed), flash, then open serial monitor.
# Usage: ./scripts/flash_monitor.sh [/dev/cu.usbserial-XXXX]
# Exit monitor: Ctrl+]
set -eu

SCRIPT_DIR="$(CDPATH= cd -- "$(dirname "$0")" && pwd)"
# shellcheck disable=SC1091
. "$SCRIPT_DIR/lib/common.sh"

dhartisense_source_idf
PORT_RESOLVED="$(dhartisense_resolve_port "${1:-}")"
dhartisense_cd_firmware

if [ ! -f sdkconfig ] && [ ! -f build/config/sdkconfig.json ]; then
    idf.py set-target esp32
fi

echo "Flash + monitor on $PORT_RESOLVED ..."
idf.py -p "$PORT_RESOLVED" flash monitor
