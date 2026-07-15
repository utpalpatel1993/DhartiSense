#!/usr/bin/env sh
# Clean ESP-IDF build artifacts (idf.py fullclean).
set -eu

SCRIPT_DIR="$(CDPATH= cd -- "$(dirname "$0")" && pwd)"
# shellcheck disable=SC1091
. "$SCRIPT_DIR/lib/common.sh"

dhartisense_source_idf
dhartisense_cd_firmware

idf.py fullclean
echo "Clean complete."
