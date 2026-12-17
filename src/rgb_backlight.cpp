#if defined(CROWPANEL7) || defined(FNK0115Q)
#include "rgb_backlight.h"
#if defined(FNK0115Q)
#include "fnk0115q_board.h"
#else
#include "crowpanel7_board.h"
#endif
#if !defined(FNK0115Q)
#include <Wire.h>
#endif
#include <Arduino.h>

namespace RgbBL {

#if defined(FNK0115Q)
// ---- Freenove FNK0115Q: GPIO2 into the SY7200A's EN/PWM --------------------
//
// The vendor sketch drives the pin HIGH and nothing else; the SY7200A takes
// PWM on that pin, so LEDC dims it the way every other GPIO backlight here
// does. 5 kHz, 8-bit, like the 2.8" boards -- and OFF until applyBrightness()
// runs, so the panel never flashes at boot.
//
// Core 2.x API: a CHANNEL, not the pin (ledcWrite took pins only from core 3
// on). Channel 0: no other branch of main.cpp's LEDC block runs on this
// build, so no channel is spoken for.
static const uint8_t BL_CH = 0;
static bool s_present = false;

bool begin() {
    if (s_present) return true;
    ledcSetup(BL_CH, 5000, 8);
    ledcAttachPin(FNK_BL_PIN, BL_CH);
    ledcWrite(BL_CH, 0);
    s_present = true;
    return true;
}

bool present() { return s_present; }

void set(uint8_t level) {
    if (!s_present) return;
    ledcWrite(BL_CH, level);
}

#else
// ---- CrowPanel 7: the STC8H1K28 helper, over I2C ---------------------------

static bool s_present = false;

static bool send(uint8_t command) {
    if (!s_present) return false;
    Wire.beginTransmission(STC8_ADDR);
    Wire.write(command);
    return Wire.endTransmission() == 0;
}

bool begin() {
    Wire.beginTransmission(STC8_ADDR);
    s_present = (Wire.endTransmission() == 0);
    return s_present;
}

bool present() { return s_present; }

void set(uint8_t level) {
    if (level == 0) { send(STC8_BL_OFF); return; }
    send((uint8_t)(STC8_BL_DIMMEST - ((uint32_t)level * STC8_BL_DIMMEST) / 255));
}

#endif  // FNK0115Q

}  // namespace RgbBL
#endif  // CROWPANEL7 || FNK0115Q
