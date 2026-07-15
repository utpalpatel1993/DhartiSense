#!/usr/bin/env sh
exec "$(CDPATH= cd -- "$(dirname "$0")" && pwd)/scripts/flash_monitor.sh" "$@"
