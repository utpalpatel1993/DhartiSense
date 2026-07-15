#!/usr/bin/env sh
# Verify ESP-IDF / tools for DhartiSense bring-up.
set -eu

SCRIPT_DIR="$(CDPATH= cd -- "$(dirname "$0")" && pwd)"
# shellcheck disable=SC1091
. "$SCRIPT_DIR/lib/common.sh"

echo "=== DhartiSense environment check ==="
echo "Repo:     $ROOT_DIR"
echo "Firmware: $FIRMWARE_DIR"

if dhartisense_source_idf; then
    echo "IDF_PATH: ${IDF_PATH:-"(not set)"}"
    echo "idf.py:   $(command -v idf.py)"
    idf.py --version || true
else
    echo "FAIL: ESP-IDF not available"
    exit 1
fi

echo ""
echo "=== Serial ports ==="
if ports="$(dhartisense_list_ports)" && [ -n "$ports" ]; then
    echo "$ports" | sed 's/^/  /'
else
    echo "  (none detected — plug in ESP32 with a data USB cable)"
fi

echo ""
echo "=== Firmware tree ==="
if [ -f "$FIRMWARE_DIR/CMakeLists.txt" ]; then
    echo "  OK: $FIRMWARE_DIR/CMakeLists.txt"
else
    echo "  FAIL: missing firmware/CMakeLists.txt"
    exit 1
fi

echo ""
echo "Ready. Next:"
echo "  ./scripts/build.sh"
echo "  ./scripts/list_ports.sh"
echo "  ./scripts/flash_monitor.sh"
