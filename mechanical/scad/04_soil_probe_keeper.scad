// Capacitive soil PCB keeper + ground stake
// Clamps electronics end; sensing blade hangs free below soil line.
include <dhartisense_dims.scad>

slot_w = SOIL_W + 2 * CLEAR;
slot_t = SOIL_T + 2 * CLEAR + 0.4;
clamp_h = SOIL_ELEC_H + 4;
clamp_l = 34;
clamp_outer_w = slot_w + 2 * WALL + 4;
clamp_outer_t = slot_t + 2 * WALL + 2;

stake_h = 90;
stake_tip = 25;
plate_t = 3;

union() {
    // Clamp body
    difference() {
        translate([0, 0, 0])
            rounded_box([clamp_l, clamp_outer_w, clamp_outer_t], r = 1.5);

        // Vertical PCB slot through clamp
        translate([WALL, (clamp_outer_w - slot_w) / 2, (clamp_outer_t - slot_t) / 2])
            cube([clamp_l, slot_w, slot_t]);

        // Wire exit at top
        translate([clamp_l - WALL - 8, (clamp_outer_w - 8) / 2, clamp_outer_t / 2 - 2])
            cube([10, 8, clamp_outer_t]);
    }

    // Stake shaft under clamp
    translate([clamp_l / 2 - 4, clamp_outer_w / 2 - 3, -stake_h])
        cube([8, 6, stake_h]);

    // Soil-line flange
    translate([clamp_l / 2 - 14, clamp_outer_w / 2 - 12, -2])
        rounded_box([28, 24, plate_t], r = 2);

    // Pointed tip
    translate([clamp_l / 2, clamp_outer_w / 2, -stake_h - stake_tip + 0.1])
        rotate([0, 0, 45])
            linear_extrude(height = stake_tip, scale = 0.05)
                square([10, 10], center = true);
}
