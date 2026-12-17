// SquachWatch-CYD — the RGB boards' backlight, behind one seam.
//
// Two boards, two completely different backlights, one namespace:
//
//   CrowPanel 7: no backlight pin at all. An STC8H1K28 helper MCU at I2C
//   0x30 owns it, driven with a bare command byte -- no register address.
//   The scale is INVERTED: 0 is brightest, 244 is dimmest, 245 is off.
//   Elecrow states the rest of the command space is undocumented, so
//   nothing else is ever sent.
//
//   Freenove FNK0115Q: GPIO2, an SY7200A boost LED driver's EN/PWM pin.
//   PWM-dimmed on LEDC; the vendor sketch just drives it HIGH.
//
// Both keep the firmware's own 0..255 convention, 255 brightest.
//
// The CrowPanel 7 side shares Wire with the GT911, so whoever calls
// Wire.begin() first wins and nobody may call Wire.end().
#pragma once
#include <stdint.h>

namespace RgbBL {
    // Brings the backlight up. CrowPanel 7: probes the helper (Wire must
    // already be begun). FNK0115Q: attaches LEDC to GPIO2, dark.
    bool begin();
    bool present();
    // level is the firmware's own 0..255 convention, 255 brightest.
    void set(uint8_t level);
}
