#!/usr/bin/env python3
"""Generate DhartiSense prototype STLs without OpenSCAD (pure Python)."""
from __future__ import annotations

import math
import os
import struct
from pathlib import Path

OUT = Path(__file__).resolve().parent / "stl"
CLEAR = 0.6
WALL = 2.0
FLOOR = 2.0


class Mesh:
    def __init__(self) -> None:
        self.tris: list[tuple[tuple[float, float, float], ...]] = []

    def add_tri(self, a, b, c) -> None:
        self.tris.append((a, b, c))

    def add_quad(self, a, b, c, d) -> None:
        self.add_tri(a, b, c)
        self.add_tri(a, c, d)

    def translate(self, dx, dy, dz) -> "Mesh":
        m = Mesh()
        for a, b, c in self.tris:
            m.add_tri(
                (a[0] + dx, a[1] + dy, a[2] + dz),
                (b[0] + dx, b[1] + dy, b[2] + dz),
                (c[0] + dx, c[1] + dy, c[2] + dz),
            )
        return m

    def merge(self, other: "Mesh") -> "Mesh":
        m = Mesh()
        m.tris = self.tris + other.tris
        return m

    def write_stl(self, path: Path, name: str = "part") -> None:
        path.parent.mkdir(parents=True, exist_ok=True)
        with path.open("wb") as f:
            header = name.encode("ascii", "ignore")[:80].ljust(80, b"\0")
            f.write(header)
            f.write(struct.pack("<I", len(self.tris)))
            for a, b, c in self.tris:
                ux, uy, uz = b[0] - a[0], b[1] - a[1], b[2] - a[2]
                vx, vy, vz = c[0] - a[0], c[1] - a[1], c[2] - a[2]
                nx = uy * vz - uz * vy
                ny = uz * vx - ux * vz
                nz = ux * vy - uy * vx
                nlen = math.sqrt(nx * nx + ny * ny + nz * nz) or 1.0
                f.write(struct.pack("<3f", nx / nlen, ny / nlen, nz / nlen))
                f.write(struct.pack("<3f", *a))
                f.write(struct.pack("<3f", *b))
                f.write(struct.pack("<3f", *c))
                f.write(struct.pack("<H", 0))


def box(x0, y0, z0, x1, y1, z1) -> Mesh:
    """Axis-aligned solid box."""
    m = Mesh()
    # Bottom
    m.add_quad((x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0))
    # Top
    m.add_quad((x0, y0, z1), (x0, y1, z1), (x1, y1, z1), (x1, y0, z1))
    # Sides
    m.add_quad((x0, y0, z0), (x0, y0, z1), (x1, y0, z1), (x1, y0, z0))
    m.add_quad((x1, y0, z0), (x1, y0, z1), (x1, y1, z1), (x1, y1, z0))
    m.add_quad((x1, y1, z0), (x1, y1, z1), (x0, y1, z1), (x0, y1, z0))
    m.add_quad((x0, y1, z0), (x0, y1, z1), (x0, y0, z1), (x0, y0, z0))
    return m


def hollow_box(ox0, oy0, oz0, ox1, oy1, oz1, wall, floor, open_top=True) -> Mesh:
    """Outer shell with open top cavity (floor thickness). Simple manifold via panels."""
    # Floor
    m = box(ox0, oy0, oz0, ox1, oy1, oz0 + floor)
    # Walls
    m = m.merge(box(ox0, oy0, oz0 + floor, ox0 + wall, oy1, oz1))  # -X
    m = m.merge(box(ox1 - wall, oy0, oz0 + floor, ox1, oy1, oz1))  # +X
    m = m.merge(box(ox0 + wall, oy0, oz0 + floor, ox1 - wall, oy0 + wall, oz1))  # -Y
    m = m.merge(box(ox0 + wall, oy1 - wall, oz0 + floor, ox1 - wall, oy1, oz1))  # +Y
    if not open_top:
        m = m.merge(box(ox0, oy0, oz1 - wall, ox1, oy1, oz1))
    return m


def cyl(cx, cy, z0, z1, r, segs=24) -> Mesh:
    m = Mesh()
    for i in range(segs):
        a0 = 2 * math.pi * i / segs
        a1 = 2 * math.pi * (i + 1) / segs
        x0, y0 = cx + r * math.cos(a0), cy + r * math.sin(a0)
        x1, y1 = cx + r * math.cos(a1), cy + r * math.sin(a1)
        # side
        m.add_quad((x0, y0, z0), (x1, y1, z0), (x1, y1, z1), (x0, y0, z1))
        # bottom fan
        m.add_tri((cx, cy, z0), (x1, y1, z0), (x0, y0, z0))
        # top fan
        m.add_tri((cx, cy, z1), (x0, y0, z1), (x1, y1, z1))
    return m


def pyramid_tip(cx, cy, z_top, tip_h, half=7.0) -> Mesh:
    """Square pyramid pointing down from z_top to z_top-tip_h."""
    m = Mesh()
    tip = (cx, cy, z_top - tip_h)
    a = (cx - half, cy - half, z_top)
    b = (cx + half, cy - half, z_top)
    c = (cx + half, cy + half, z_top)
    d = (cx - half, cy + half, z_top)
    m.add_tri(a, b, tip)
    m.add_tri(b, c, tip)
    m.add_tri(c, d, tip)
    m.add_tri(d, a, tip)
    m.add_quad(a, d, c, b)
    return m


def make_esp32_cradle() -> Mesh:
    ESP32_L, ESP32_W = 52.5, 28.5
    inner_l = ESP32_L + 2 * CLEAR
    inner_w = ESP32_W + 2 * CLEAR
    outer_l = inner_l + 2 * WALL
    outer_w = inner_w + 2 * WALL
    outer_h = FLOOR + 8
    m = hollow_box(0, 0, 0, outer_l, outer_w, outer_h, WALL, FLOOR)
    # USB notch: remove middle of -X wall by not including that segment —
    # approximate with thinner side rails: rebuild -X wall as two stubs
    # Simpler: add floor rails only already done; cut USB by omitting center of -X.
    # Rebuild: start fresh with floor + 3 walls + USB stubs
    m = box(0, 0, 0, outer_l, outer_w, FLOOR)
    usb_w = 10.0
    gap0 = (outer_w - usb_w) / 2
    # -X wall stubs around USB
    m = m.merge(box(0, 0, FLOOR, WALL, gap0, outer_h))
    m = m.merge(box(0, gap0 + usb_w, FLOOR, WALL, outer_w, outer_h))
    # +X full
    m = m.merge(box(outer_l - WALL, 0, FLOOR, outer_l, outer_w, outer_h))
    # Y walls with mid notches for wire relief
    notch_x0 = outer_l / 2 - 8
    notch_x1 = outer_l / 2 + 8
    m = m.merge(box(WALL, 0, FLOOR, notch_x0, WALL, outer_h))
    m = m.merge(box(notch_x1, 0, FLOOR, outer_l - WALL, WALL, outer_h))
    m = m.merge(box(WALL, outer_w - WALL, FLOOR, notch_x0, outer_w, outer_h))
    m = m.merge(box(notch_x1, outer_w - WALL, FLOOR, outer_l - WALL, outer_w, outer_h))
    # low rails under notches
    m = m.merge(box(notch_x0, 0, FLOOR, notch_x1, WALL, FLOOR + 3))
    m = m.merge(box(notch_x0, outer_w - WALL, FLOOR, notch_x1, outer_w, FLOOR + 3))
    return m


def make_module_tray() -> Mesh:
    BB_L, BB_W = 83.0, 55.0
    MAX485_L, MAX485_W = 44.0, 14.5
    tray_l = BB_L + MAX485_L + 20
    tray_w = max(BB_W, 28.5 + 20) + 2 * WALL + 4
    tray_h = FLOOR + 8
    m = box(0, 0, 0, tray_l, tray_w, FLOOR)
    # Outer rim
    m = m.merge(box(0, 0, FLOOR, tray_l, WALL, tray_h))
    m = m.merge(box(0, tray_w - WALL, FLOOR, tray_l, tray_w, tray_h))
    m = m.merge(box(0, WALL, FLOOR, WALL, tray_w - WALL, tray_h))
    m = m.merge(box(tray_l - WALL, WALL, FLOOR, tray_l, tray_w - WALL, tray_h))
    # Divider between breadboard and MAX485
    div_x = WALL + 2 + BB_L + 3
    m = m.merge(box(div_x, WALL, FLOOR, div_x + WALL, tray_w - WALL, tray_h))
    # End stop after MAX485 pocket
    mx1 = div_x + WALL + MAX485_L + 2 * CLEAR + 2
    if mx1 < tray_l - WALL:
        m = m.merge(box(mx1, WALL, FLOOR, mx1 + WALL, tray_w - WALL, tray_h))
    return m


def make_dht_cage() -> Mesh:
    cavity_w = 16 + 2 * CLEAR + 2
    cavity_d = 28 + 2 * CLEAR + 2
    cavity_h = 8 + 6
    outer_w = cavity_w + 2 * WALL
    outer_d = cavity_d + 2 * WALL
    outer_h = cavity_h + FLOOR
    m = hollow_box(0, 0, 0, outer_w, outer_d, outer_h, WALL, FLOOR)
    # Top grate bars
    for i in range(3):
        x = WALL + 3 + i * 5
        m = m.merge(box(x, WALL, outer_h - WALL, x + 1.5, outer_d - WALL, outer_h))
    for j in range(4):
        y = WALL + 3 + j * 5
        m = m.merge(box(WALL, y, outer_h - WALL, outer_w - WALL, y + 1.5, outer_h))
    # Wire exit notch bottom of -Y wall: rebuild -Y as stubs
    # Already have full -Y; add nothing — user can clip wire under. Optional slot:
    return m


def make_soil_keeper() -> Mesh:
    SOIL_W, SOIL_T = 23.0, 4.0
    slot_w = SOIL_W + 2 * CLEAR
    slot_t = SOIL_T + 2 * CLEAR + 0.4
    clamp_l = 34
    clamp_outer_w = slot_w + 2 * WALL + 4
    clamp_outer_t = slot_t + 2 * WALL + 2
    stake_h = 90
    # U-channel clamp (PCB slides into open +X end)
    m = box(0, 0, 0, clamp_l, WALL + 2, clamp_outer_t)  # -Y wall
    m = m.merge(box(0, clamp_outer_w - WALL - 2, 0, clamp_l, clamp_outer_w, clamp_outer_t))
    m = m.merge(box(0, WALL + 2, 0, clamp_l, clamp_outer_w - WALL - 2, WALL + 1))  # floor
    m = m.merge(
        box(0, WALL + 2, clamp_outer_t - WALL - 1, clamp_l, clamp_outer_w - WALL - 2, clamp_outer_t)
    )
    # End stop at -X
    m = m.merge(box(0, WALL + 2, WALL + 1, WALL, clamp_outer_w - WALL - 2, clamp_outer_t - WALL - 1))
    # Flange
    m = m.merge(box(clamp_l / 2 - 14, clamp_outer_w / 2 - 12, -2, clamp_l / 2 + 14, clamp_outer_w / 2 + 12, 1))
    # Stake
    m = m.merge(
        box(
            clamp_l / 2 - 4,
            clamp_outer_w / 2 - 3,
            -stake_h,
            clamp_l / 2 + 4,
            clamp_outer_w / 2 + 3,
            0,
        )
    )
    m = m.merge(pyramid_tip(clamp_l / 2, clamp_outer_w / 2, -stake_h, 25, half=5))
    return m


def make_cable_clip() -> Mesh:
    clip_l, clip_w, clip_h = 18.0, 12.0, 8.0
    # C-shaped: floor + two sides + top rails
    m = box(0, 0, 0, clip_l, clip_w, 2)
    m = m.merge(box(0, 0, 2, clip_l, 2.5, clip_h))
    m = m.merge(box(0, clip_w - 2.5, 2, clip_l, clip_w, clip_h))
    m = m.merge(box(0, 2.5, clip_h - 2, clip_l, 4.5, clip_h))
    m = m.merge(box(0, clip_w - 4.5, clip_h - 2, clip_l, clip_w - 2.5, clip_h))
    return m


def make_enclosure_base() -> Mesh:
    inner_l, inner_w, inner_h = 110.0, 78.0, 28.0
    outer_l = inner_l + 2 * WALL
    outer_w = inner_w + 2 * WALL
    outer_h = FLOOR + inner_h
    m = hollow_box(0, 0, 0, outer_l, outer_w, outer_h, WALL, FLOOR)
    # USB notch on -X: rebuild -X wall as stubs
    m = box(0, 0, 0, outer_l, outer_w, FLOOR)
    usb_y0 = outer_w / 2 - 7
    usb_y1 = outer_w / 2 + 7
    m = m.merge(box(0, 0, FLOOR, WALL, usb_y0, outer_h))
    m = m.merge(box(0, usb_y1, FLOOR, WALL, outer_w, outer_h))
    m = m.merge(box(0, usb_y0, FLOOR, WALL, usb_y1, FLOOR + 4))  # sill under USB
    m = m.merge(box(outer_l - WALL, 0, FLOOR, outer_l, outer_w, outer_h))
    m = m.merge(box(WALL, 0, FLOOR, outer_l - WALL, WALL, outer_h))
    m = m.merge(box(WALL, outer_w - WALL, FLOOR, outer_l - WALL, outer_w, outer_h))
    # Cable exit tubes as rings approximated by short boxes (slots)
    for y in (18, 34, 50, 66):
        m = m.merge(box(outer_l - WALL - 0.5, y - 3.25, FLOOR + 6, outer_l, y + 3.25, FLOOR + 12.5))
        # Leave hole by not filling center — actually that adds material. Better: punch by omitting.
        # Use open U on +X wall instead: skip full +X and use stubs with gaps
    # Rebuild +X with cable gaps
    m2 = box(0, 0, 0, outer_l, outer_w, FLOOR)
    m2 = m2.merge(box(0, 0, FLOOR, WALL, usb_y0, outer_h))
    m2 = m2.merge(box(0, usb_y1, FLOOR, WALL, outer_w, outer_h))
    m2 = m2.merge(box(0, usb_y0, FLOOR, WALL, usb_y1, FLOOR + 4))
    m2 = m2.merge(box(WALL, 0, FLOOR, outer_l - WALL, WALL, outer_h))
    m2 = m2.merge(box(WALL, outer_w - WALL, FLOOR, outer_l - WALL, outer_w, outer_h))
    # +X wall segments between cable holes
    holes = [18, 34, 50, 66]
    edges = [WALL] + [h - 3.25 for h in holes] + [h + 3.25 for h in holes] + [outer_w - WALL]
    # Simpler continuous wall with rectangular notches from outside:
    y = WALL
    segs = []
    cursor = WALL
    for h in holes:
        segs.append((cursor, h - 3.25))
        cursor = h + 3.25
    segs.append((cursor, outer_w - WALL))
    for y0, y1 in segs:
        if y1 > y0:
            m2 = m2.merge(box(outer_l - WALL, y0, FLOOR, outer_l, y1, outer_h))
    # Corner bosses
    for x in (6, outer_l - 6):
        for y in (6, outer_w - 6):
            m2 = m2.merge(cyl(x, y, FLOOR, FLOOR + 6, 4, segs=16))
            # leave pilot as absence — skip inner hole for printability (drill later)
    return m2


def make_enclosure_lid() -> Mesh:
    inner_l, inner_w = 110.0, 78.0
    outer_l = inner_l + 2 * WALL
    outer_w = inner_w + 2 * WALL
    lid_h = FLOOR + 4
    m = box(0, 0, 0, outer_l, outer_w, lid_h)
    # Inner lip
    m = m.merge(
        box(
            WALL / 2 + 0.2,
            WALL / 2 + 0.2,
            lid_h,
            outer_l - WALL / 2 - 0.2,
            outer_w - WALL / 2 - 0.2,
            lid_h + 1.4,
        )
    )
    # Vent slots as cutouts — approximate by not cutting (solid lid with raised ridges)
    for i in range(5):
        x = 30 + i * 12
        m = m.merge(box(x, outer_w / 2 - 10, lid_h - 0.5, x + 2.5, outer_w / 2 + 10, lid_h + 0.2))
    return m


def make_npk_collar() -> Mesh:
    inner_w = 45 + 2 * CLEAR
    inner_t = 15 + 2 * CLEAR
    wall = 2.4
    collar_h = 18
    outer_w = inner_w + 2 * wall
    outer_t = inner_t + 2 * wall
    flange = 8
    # Outer shell open as C-clamp
    m = box(-flange / 2, -flange / 2, 0, outer_w + flange / 2, outer_t + flange / 2, 3)
    # Four walls with split on -Y
    m = m.merge(box(0, wall, 0, wall, outer_t, collar_h))  # -X
    m = m.merge(box(outer_w - wall, wall, 0, outer_w, outer_t, collar_h))  # +X
    m = m.merge(box(0, outer_t - wall, 0, outer_w, outer_t, collar_h))  # +Y
    # -Y split into two stubs
    gap = 2.4
    mid = outer_w / 2
    m = m.merge(box(0, 0, 0, mid - gap / 2, wall, collar_h))
    m = m.merge(box(mid + gap / 2, 0, 0, outer_w, wall, collar_h))
    return m


def make_ground_stake() -> Mesh:
    enc_l = 110 + 2 * WALL
    enc_w = 78 + 2 * WALL
    plate_l = enc_l + 10
    plate_w = enc_w + 10
    plate_t = 4
    stake_h = 180
    stake_w, stake_t = 12, 8
    m = box(0, 0, 0, plate_l, plate_w, plate_t)
    m = m.merge(
        box(
            plate_l / 2 - stake_w / 2,
            plate_w / 2 - stake_t / 2,
            -stake_h,
            plate_l / 2 + stake_w / 2,
            plate_w / 2 + stake_t / 2,
            0,
        )
    )
    m = m.merge(pyramid_tip(plate_l / 2, plate_w / 2, -stake_h, 30, half=7))
    # Rib
    m = m.merge(
        box(
            plate_l / 2 - 1.5,
            plate_w / 2 - stake_t / 2 - 6,
            -40,
            plate_l / 2 + 1.5,
            plate_w / 2 + stake_t / 2 + 6,
            0,
        )
    )
    # Mount pads (print solid; drill M3)
    ox = (plate_l - enc_l) / 2
    oy = (plate_w - enc_w) / 2
    for x in (ox + 6, ox + enc_l - 6):
        for y in (oy + 6, oy + enc_w - 6):
            m = m.merge(cyl(x, y, plate_t, plate_t + 3, 5, segs=16))
    return m


def main() -> None:
    parts = {
        "01_esp32_cradle": make_esp32_cradle,
        "02_module_tray": make_module_tray,
        "03_dht22_cage": make_dht_cage,
        "04_soil_probe_keeper": make_soil_keeper,
        "05_cable_clip": make_cable_clip,
        "06_enclosure_base": make_enclosure_base,
        "07_enclosure_lid": make_enclosure_lid,
        "08_npk_probe_collar": make_npk_collar,
        "09_ground_stake_plate": make_ground_stake,
    }
    OUT.mkdir(parents=True, exist_ok=True)
    for name, fn in parts.items():
        mesh = fn()
        path = OUT / f"{name}.stl"
        mesh.write_stl(path, name)
        print(f"Wrote {path} ({len(mesh.tris)} tris)")


if __name__ == "__main__":
    main()
