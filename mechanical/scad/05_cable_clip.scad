// Cable strain-relief clip (Dupont / sensor leads)
include <dhartisense_dims.scad>

clip_l = 18;
clip_w = 12;
clip_h = 8;
cable_d = 4.5;

difference() {
    rounded_box([clip_l, clip_w, clip_h], r = 1.2);
    translate([-0.1, clip_w / 2, clip_h / 2])
        rotate([0, 90, 0])
            cylinder(h = clip_l + 0.2, d = cable_d + CLEAR, $fn = 24);
    // Slot to snap over cable
    translate([-0.1, (clip_w - 2.2) / 2, clip_h / 2])
        cube([clip_l + 0.2, 2.2, clip_h]);
}
