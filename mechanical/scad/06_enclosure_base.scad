// Field node enclosure BASE — ESP32 + MAX485 + wiring
include <dhartisense_dims.scad>

inner_l = 110;
inner_w = 78;
inner_h = 28;
outer_l = inner_l + 2 * WALL;
outer_w = inner_w + 2 * WALL;
outer_h = FLOOR + inner_h;
lid_lip = 1.6;
screw_d = 3.2;
screw_inset = 6;

difference() {
    rounded_box([outer_l, outer_w, outer_h], r = 3);

    // Main cavity
    translate([WALL, WALL, FLOOR])
        cube([inner_l, inner_w, inner_h + 1]);

    // Lid recess lip
    translate([WALL / 2, WALL / 2, outer_h - lid_lip])
        cube([outer_l - WALL, outer_w - WALL, lid_lip + 0.1]);

    // USB-C end cutout
    translate([-0.1, outer_w / 2 - 7, FLOOR + 4])
        cube([WALL + 2, 14, 8]);

    // Cable exits (soil / DHT / RS485 / probe power)
    for (y = [18, 34, 50, 66])
        translate([outer_l - WALL - 0.1, y, FLOOR + 6])
            rotate([0, 90, 0])
                cylinder(h = WALL + 0.2, d = 6.5, $fn = 20);

    // Corner screw bosses (clear holes through floor for M3)
    for (x = [screw_inset, outer_l - screw_inset])
        for (y = [screw_inset, outer_w - screw_inset])
            translate([x, y, -0.1])
                cylinder(h = FLOOR + 0.2, d = screw_d, $fn = 20);
}

// Internal bosses for future PCB mounts
for (x = [20, outer_l - 20])
    for (y = [20, outer_w - 20])
        translate([x, y, FLOOR])
            difference() {
                cylinder(h = 6, d = 8, $fn = 20);
                translate([0, 0, 1])
                    cylinder(h = 6, d = 2.6, $fn = 16); // M2.5 pilot
            }
