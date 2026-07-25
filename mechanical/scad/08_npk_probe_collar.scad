// RS485 7-in-1 probe body collar / depth marker
// Fits ~45 × 15 mm rectangular epoxy body (Niubol-class).
include <dhartisense_dims.scad>

inner_w = NPK_BODY_W + 2 * CLEAR;
inner_t = NPK_BODY_T + 2 * CLEAR;
collar_h = 18;
wall = 2.4;
outer_w = inner_w + 2 * wall;
outer_t = inner_t + 2 * wall;
flange = 8;

difference() {
    union() {
        rounded_box([outer_w, outer_t, collar_h], r = 1.5);
        // Soil-line flange
        translate([-flange / 2, -flange / 2, 0])
            rounded_box([outer_w + flange, outer_t + flange, 3], r = 2);
    }
    translate([wall, wall, -0.1])
        cube([inner_w, inner_t, collar_h + 0.2]);

    // Split so it can clip on around cable/body (print as C-clamp)
    translate([outer_w / 2 - 1.2, -0.1, -0.1])
        cube([2.4, wall + 0.2, collar_h + 0.2]);
}
