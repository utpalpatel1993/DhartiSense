// Ground stake + mast plate for enclosure (M3 holes match enclosure corners span)
include <dhartisense_dims.scad>

// Enclosure outer footprint from 06_enclosure_base
enc_l = 110 + 2 * WALL;
enc_w = 78 + 2 * WALL;
plate_l = enc_l + 10;
plate_w = enc_w + 10;
plate_t = 4;
stake_h = 180;
stake_w = 12;
stake_t = 8;
screw_d = 3.2;
screw_inset_from_enc = 6; // matches enclosure

difference() {
    union() {
        rounded_box([plate_l, plate_w, plate_t], r = 3);
        // Stake
        translate([plate_l / 2 - stake_w / 2, plate_w / 2 - stake_t / 2, -stake_h])
            cube([stake_w, stake_t, stake_h]);
        // Tip
        translate([plate_l / 2, plate_w / 2, -stake_h - 30 + 0.1])
            rotate([0, 0, 45])
                linear_extrude(height = 30, scale = 0.08)
                    square([14, 14], center = true);
        // Side ribs
        translate([plate_l / 2 - 1.5, plate_w / 2 - stake_t / 2 - 6, -40])
            cube([3, stake_t + 12, 40]);
    }

    // Mounting holes aligned to enclosure corners
    ox = (plate_l - enc_l) / 2;
    oy = (plate_w - enc_w) / 2;
    for (x = [ox + screw_inset_from_enc, ox + enc_l - screw_inset_from_enc])
        for (y = [oy + screw_inset_from_enc, oy + enc_w - screw_inset_from_enc])
            translate([x, y, -0.1])
                cylinder(h = plate_t + 0.2, d = screw_d, $fn = 20);

    // Cable pass-through in plate
    translate([plate_l / 2, plate_w - 12, -0.1])
        cylinder(h = plate_t + 0.2, d = 12, $fn = 24);
}
