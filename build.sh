#!/usr/bin/env sh
# Convenience wrapper → scripts/build.sh
exec "$(CDPATH= cd -- "$(dirname "$0")" && pwd)/scripts/build.sh" "$@"
