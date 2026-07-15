#!/usr/bin/env sh
# List likely ESP32 USB serial ports (macOS + Linux).
set -eu

SCRIPT_DIR="$(CDPATH= cd -- "$(dirname "$0")" && pwd)"
# shellcheck disable=SC1091
. "$SCRIPT_DIR/lib/common.sh"

ports="$(dhartisense_list_ports)"
if [ -z "$ports" ]; then
    echo "No USB serial ports found."
    echo "Check: ESP32 plugged in, data USB-C cable (not charge-only), drivers if needed."
    exit 1
fi

echo "Serial ports:"
echo "$ports" | while IFS= read -r p; do
    [ -n "$p" ] && echo "  $p"
done
echo ""
echo "Example:"
echo "  ./scripts/flash_monitor.sh $(echo "$ports" | head -n1)"
