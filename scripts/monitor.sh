#!/usr/bin/env sh
set -eu

ROOT_DIR="$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)"
FIRMWARE_DIR="$ROOT_DIR/firmware"
PORT="${PORT:-${1:-}}"

if [ -z "$PORT" ]; then
    echo "Usage: PORT=/dev/ttyUSB0 $0" >&2
    echo "   or: $0 /dev/ttyUSB0" >&2
    exit 1
fi

if [ -z "${IDF_PATH:-}" ]; then
    if [ -f "$HOME/esp/esp-idf/export.sh" ]; then
        # shellcheck disable=SC1091
        . "$HOME/esp/esp-idf/export.sh"
    elif [ -f "$HOME/esp-idf/export.sh" ]; then
        # shellcheck disable=SC1091
        . "$HOME/esp-idf/export.sh"
    else
        echo "IDF_PATH is not set. Source ESP-IDF export.sh or set IDF_PATH." >&2
        exit 1
    fi
fi

cd "$FIRMWARE_DIR"
idf.py -p "$PORT" monitor
