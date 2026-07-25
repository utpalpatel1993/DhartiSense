// DhartiSense — shared prototype dimensions (mm)
// Sourced from common vendor / datasheet sizes; add clearance for FDM.
// Tune CLEAR if a part is tight or loose on your exact modules.

CLEAR = 0.6;          // general FDM clearance per side
WALL  = 2.0;
FLOOR = 2.0;

// ELEGOO / DOIT-class ESP32-WROOM-32 DevKit (30-pin), USB-C variants ~51–55 × ~28–29
ESP32_L = 52.5;
ESP32_W = 28.5;
ESP32_H = 14.0;       // board + tallest parts (USB, buttons)
ESP32_USB_W = 10.0;   // USB-C cutout width
ESP32_USB_H = 5.0;

// Half-size breadboard (Miuzei kits often include ~82 × 55)
BB_L = 83.0;
BB_W = 55.0;
BB_H = 10.0;

// MAX485 TTL module (common blue PCB)
MAX485_L = 44.0;
MAX485_W = 14.5;
MAX485_H = 14.0;

// Capacitive soil moisture v1.2 PCB
SOIL_L = 98.0;
SOIL_W = 23.0;
SOIL_T = 4.0;
SOIL_ELEC_H = 28.0;   // keep electronics above soil line

// DHT22 / AM2302 plastic body (datasheet big size ~22×28×5; modules vary)
DHT_BODY_W = 16.0;
DHT_BODY_D = 28.0;
DHT_BODY_H = 8.0;

// RS485 7-in-1 integrated probe body (Niubol-class: ~45 × 15 × 123–138)
NPK_BODY_W = 45.0;
NPK_BODY_T = 15.0;
NPK_BODY_L = 130.0;
NPK_CABLE_D = 6.0;

module rounded_box(size, r = 1.5, center = false) {
    x = size[0]; y = size[1]; z = size[2];
    translate(center ? [-x/2, -y/2, -z/2] : [0, 0, 0])
    hull() {
        for (xi = [r, x - r])
            for (yi = [r, y - r])
                translate([xi, yi, 0])
                    cylinder(h = z, r = r, $fn = 24);
    }
}
