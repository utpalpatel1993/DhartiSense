#!/usr/bin/env bash
# Prefer Python mesh export (reliable). Optional: OpenSCAD if OPENSCAD_FORCE=1.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"

if [[ "${OPENSCAD_FORCE:-0}" == "1" ]] && command -v openscad >/dev/null; then
  SCAD="$ROOT/scad"
  STL="$ROOT/stl"
  mkdir -p "$STL"
  for p in 01_esp32_cradle 02_module_tray 03_dht22_cage 04_soil_probe_keeper \
           05_cable_clip 06_enclosure_base 07_enclosure_lid 08_npk_probe_collar \
           09_ground_stake_plate; do
    echo "OpenSCAD: $p.stl"
    (cd "$SCAD" && openscad -o "$STL/$p.stl" "$p.scad")
  done
else
  python3 "$ROOT/generate_stls.py"
fi

ls -la "$ROOT/stl"
