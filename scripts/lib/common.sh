# Shared helpers for DhartiSense ESP32 scripts (sourced, not executed).
# Callers should set SCRIPT_DIR to their own directory before sourcing.
# shellcheck shell=sh

if [ -z "${SCRIPT_DIR:-}" ]; then
    SCRIPT_DIR="$(CDPATH= cd -- "$(dirname "$0")" && pwd)"
fi

ROOT_DIR="$(CDPATH= cd -- "$SCRIPT_DIR/.." && pwd)"
FIRMWARE_DIR="$ROOT_DIR/firmware"
SCRIPTS_DIR="$ROOT_DIR/scripts"

dhartisense_source_idf() {
    if [ -n "${IDF_PATH:-}" ] && command -v idf.py >/dev/null 2>&1; then
        return 0
    fi

    if [ -f "$HOME/esp/esp-idf/export.sh" ]; then
        # shellcheck disable=SC1091
        . "$HOME/esp/esp-idf/export.sh"
    elif [ -f "$HOME/esp-idf/export.sh" ]; then
        # shellcheck disable=SC1091
        . "$HOME/esp-idf/export.sh"
    else
        echo "ESP-IDF not found." >&2
        echo "Install ESP-IDF v5.x, then either:" >&2
        echo "  . \$HOME/esp/esp-idf/export.sh" >&2
        echo "  or set IDF_PATH" >&2
        echo "See: https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/" >&2
        return 1
    fi

    if ! command -v idf.py >/dev/null 2>&1; then
        echo "idf.py still not on PATH after sourcing export.sh." >&2
        return 1
    fi
}

dhartisense_list_ports() {
    # macOS + Linux common USB-UART names
    ls /dev/cu.usbserial* /dev/cu.wchusbserial* /dev/cu.SLAB_USBtoUART* \
       /dev/cu.usbmodem* /dev/ttyUSB* /dev/ttyACM* 2>/dev/null || true
}

dhartisense_resolve_port() {
    # Usage: dhartisense_resolve_port [optional_arg]
    # Honors PORT env, then $1, then auto-detect if exactly one device.
    _arg="${1:-}"

    if [ -n "${PORT:-}" ]; then
        printf '%s\n' "$PORT"
        return 0
    fi

    if [ -n "$_arg" ]; then
        printf '%s\n' "$_arg"
        return 0
    fi

    _ports="$(dhartisense_list_ports | tr '\n' ' ')"
    _count=0
    _first=""
    for _p in $_ports; do
        [ -z "$_p" ] && continue
        _count=$((_count + 1))
        if [ -z "$_first" ]; then
            _first="$_p"
        fi
    done

    if [ "$_count" -eq 1 ]; then
        printf '%s\n' "$_first"
        return 0
    fi

    if [ "$_count" -eq 0 ]; then
        echo "No serial port found. Plug in the ESP32 (data USB-C cable) and retry." >&2
        echo "Or pass a port: PORT=/dev/cu.usbserial-XXXX $0" >&2
        return 1
    fi

    echo "Multiple serial ports found:" >&2
    dhartisense_list_ports | sed 's/^/  /' >&2
    echo "Pick one: PORT=/dev/cu.... $0" >&2
    echo "  or: $0 /dev/cu...." >&2
    return 1
}

dhartisense_cd_firmware() {
    if [ ! -d "$FIRMWARE_DIR" ]; then
        echo "Firmware directory not found: $FIRMWARE_DIR" >&2
        return 1
    fi
    cd "$FIRMWARE_DIR"
}
