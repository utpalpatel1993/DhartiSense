// Module tray — pockets for half breadboard + ESP32 cradle zone + MAX485
include <dhartisense_dims.scad>

tray_l = BB_L + MAX485_L + 20;
tray_w = max(BB_W, ESP32_W + 20) + 2 * WALL + 4;
tray_h = FLOOR + 8;
lip = 2.5;

difference() {
    rounded_box([tray_l, tray_w, tray_h], r = 3);

    // Breadboard well
    translate([WALL + 2, (tray_w - (BB_W + 2 * CLEAR)) / 2, FLOOR])
        cube([BB_L + 2 * CLEAR, BB_W + 2 * CLEAR, tray_h]);

    // MAX485 well (beside breadboard)
    mx = WALL + 2 + BB_L + 6;
    my = (tray_w - (MAX485_W + 2 * CLEAR)) / 2;
    translate([mx, my, FLOOR])
        cube([MAX485_L + 2 * CLEAR, MAX485_W + 2 * CLEAR, tray_h]);

    // Cable exit slots on long edges
    translate([tray_l / 3, -0.1, FLOOR + 2])
        cube([12, WALL + 1, tray_h]);
    translate([tray_l / 3, tray_w - WALL - 0.9, FLOOR + 2])
        cube([12, WALL + 1, tray_h]);
}

// Label ledge text optional — skip for clean STL
