// ESP32 DevKit desk cradle — USB-C end open, snug pocket for ~52.5×28.5 board
include <dhartisense_dims.scad>

inner_l = ESP32_L + 2 * CLEAR;
inner_w = ESP32_W + 2 * CLEAR;
outer_l = inner_l + 2 * WALL;
outer_w = inner_w + 2 * WALL;
outer_h = FLOOR + 8;

difference() {
    rounded_box([outer_l, outer_w, outer_h], r = 2);
    // Board pocket
    translate([WALL, WALL, FLOOR])
        cube([inner_l, inner_w, outer_h]);
    // USB-C cutout (short end, -X)
    translate([-0.1, (outer_w - ESP32_USB_W) / 2, FLOOR + 1])
        cube([WALL + 2, ESP32_USB_W, ESP32_USB_H + 2]);
    // Side wire relief notches (GPIO access)
    translate([outer_l / 2 - 8, -0.1, FLOOR + 3])
        cube([16, WALL + 0.2, outer_h]);
    translate([outer_l / 2 - 8, outer_w - WALL - 0.1, FLOOR + 3])
        cube([16, WALL + 0.2, outer_h]);
}
