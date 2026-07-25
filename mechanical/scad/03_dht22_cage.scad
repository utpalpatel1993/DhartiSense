// DHT22 / AM2302 vented radiation-style cage (snap-over sensor body)
include <dhartisense_dims.scad>

cavity_w = DHT_BODY_W + 2 * CLEAR + 2;
cavity_d = DHT_BODY_D + 2 * CLEAR + 2;
cavity_h = DHT_BODY_H + 6;
outer_w = cavity_w + 2 * WALL;
outer_d = cavity_d + 2 * WALL;
outer_h = cavity_h + FLOOR;
vent_r = 1.6;

difference() {
    rounded_box([outer_w, outer_d, outer_h], r = 2);

    // Sensor cavity (open bottom for drop-over / open top for airflow)
    translate([WALL, WALL, FLOOR])
        cube([cavity_w, cavity_d, outer_h]);

    // Bottom wire exit
    translate([(outer_w - 6) / 2, -0.1, FLOOR])
        cube([6, WALL + 1, 5]);

    // Side vents (louvers)
    for (z = [FLOOR + 3 : 5 : outer_h - 3]) {
        for (y = [WALL + 4 : 6 : outer_d - WALL - 4]) {
            translate([-0.1, y, z])
                rotate([0, 90, 0])
                    cylinder(h = WALL + 0.2, r = vent_r, $fn = 16);
            translate([outer_w - WALL - 0.1, y, z])
                rotate([0, 90, 0])
                    cylinder(h = WALL + 0.2, r = vent_r, $fn = 16);
        }
    }

    // Top grate
    for (x = [WALL + 4 : 5 : outer_w - WALL - 4])
        for (y = [WALL + 4 : 5 : outer_d - WALL - 4])
            translate([x, y, outer_h - WALL - 0.1])
                cylinder(h = WALL + 0.2, r = 1.4, $fn = 12);
}
