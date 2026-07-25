// Field node enclosure LID — mates with 06_enclosure_base
include <dhartisense_dims.scad>

inner_l = 110;
inner_w = 78;
outer_l = inner_l + 2 * WALL;
outer_w = inner_w + 2 * WALL;
lid_h = FLOOR + 4;
lip = 1.4;
screw_d = 3.2;
screw_inset = 6;

difference() {
    union() {
        rounded_box([outer_l, outer_w, lid_h], r = 3);
        // Inner lip
        translate([WALL / 2 + 0.15, WALL / 2 + 0.15, lid_h])
            rounded_box([outer_l - WALL - 0.3, outer_w - WALL - 0.3, lip], r = 2);
    }

    // Lightening / future gasket channel (optional shallow groove)
    translate([WALL + 2, WALL + 2, lid_h - 0.8])
        difference() {
            rounded_box([inner_l - 4, inner_w - 4, 1], r = 1.5);
            translate([2, 2, -0.1])
                rounded_box([inner_l - 8, inner_w - 8, 1.2], r = 1.2);
        }

    // Corner screw holes
    for (x = [screw_inset, outer_l - screw_inset])
        for (y = [screw_inset, outer_w - screw_inset])
            translate([x, y, -0.1])
                cylinder(h = lid_h + lip + 0.2, d = screw_d, $fn = 20);

    // Small vent slots (top) — keep electronics cooler; seal later if needed
    for (i = [0 : 4])
        translate([30 + i * 12, outer_w / 2 - 10, -0.1])
            cube([2.5, 20, FLOOR + 0.2]);
}
