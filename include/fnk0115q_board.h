// SquachWatch-CYD — Freenove ESP32-S3 Display FNK0115Q (5.0" IPS) board facts.
//
// ESP32-S3R8 module (N16R8: 16 MB flash, 8 MB OCTAL PSRAM), an 800x480 RGB
// parallel panel, a GT911 capacitive controller on I2C 19/20, an SY7200A boost
// LED driver for the backlight on GPIO2, and an NS4168 I2S class-D amp feeding
// the onboard speaker. USB-C reaches UART0 through a CH340C, so there is no
// native USB.
//
// Every number here comes from Freenove's own sketches and the FNK0115Q docs
// (Sketch_16.1_LVGL_Music/lvgl_display.h, Sketch_08.1_Music/music.h), checked
// against their schematic. The RGB panel is driven by the SAME esp_lcd stack
// as the CrowPanel 7 (rgb_panel.h) — the macro names below are that
// stack's, not a second vocabulary.
#pragma once

// ---- Geometry -------------------------------------------------------------
#define PANEL_W 800
#define PANEL_H 480

// ---- RGB565 data pins -----------------------------------------------------
// Blue first: esp_lcd's data_gpio_nums[0..15] are wired B0..B4, G0..G5, R0..R4.
#define LCD_B0 8
#define LCD_B1 3
#define LCD_B2 46
#define LCD_B3 9
#define LCD_B4 1
#define LCD_G0 5
#define LCD_G1 6
#define LCD_G2 7
#define LCD_G3 15
#define LCD_G4 16
#define LCD_G5 4
#define LCD_R0 45
#define LCD_R1 48
#define LCD_R2 47
#define LCD_R3 21
#define LCD_R4 14

#define LCD_DE    40
#define LCD_VSYNC 41
#define LCD_HSYNC 39
#define LCD_PCLK  42

// ---- Timing ---------------------------------------------------------------
// Freenove's own numbers (lvgl_display.cpp): porches 4/4/8 both axes and a
// 13 MHz pixel clock, latched on the falling edge. The CrowPanel's 16 MHz was
// a MEASURED ceiling on that panel; this one ships at 13 MHz from the maker
// and nothing here has been benched against a higher clock yet.
#define LCD_HSYNC_POLARITY    0
#define LCD_HSYNC_FRONT_PORCH 4
#define LCD_HSYNC_PULSE_WIDTH 4
#define LCD_HSYNC_BACK_PORCH  8
#define LCD_VSYNC_POLARITY    0
#define LCD_VSYNC_FRONT_PORCH 4
#define LCD_VSYNC_PULSE_WIDTH 4
#define LCD_VSYNC_BACK_PORCH  8
#define LCD_DE_IDLE_HIGH      0
#define LCD_PCLK_ACTIVE_NEG   1
#define LCD_PCLK_HZ           13000000L

// ---- Backlight ------------------------------------------------------------
// An SY7200A boost LED driver whose EN/PWM pin is GPIO2. Freenove's own
// sketch just drives it HIGH; the SY7200A takes PWM on that pin, so RgbBL
// dims it with LEDC (rgb_backlight.cpp).
#define FNK_BL_PIN 2

// ---- I2C: touch -----------------------------------------------------------
// GT911 on SDA 19 / SCL 20, reset on 38. Its INT is deliberately -1: the
// physical INT line lands on IO18, which is the I2S LRCLK below, so the
// firmware never claims it and polls the chip instead (Freenove's own sketch
// does exactly this). With INT floating at power-on the controller latches
// 0x14 rather than 0x5D; Gt911::identify() tries both.
#define PIN_I2C_SDA    19
#define PIN_I2C_SCL    20
#define PIN_TOUCH_RST  38
#define PIN_TOUCH_INT  -1
#define I2C_HZ         400000

#define GT911_ADDR_A   0x5D
#define GT911_ADDR_B   0x14

#define GT911_REG_PRODUCT_ID 0x8140
#define GT911_REG_STATUS     0x814E
// 0x814F, NOT 0x8150. One byte late makes x out of (x_hi | y_lo << 8), so
// every real finger lands past 1024 and looks like a ghost contact.
#define GT911_REG_POINT1     0x814F

// ---- Audio ----------------------------------------------------------------
// NS4168 I2S class-D amp straight off the ESP32: no codec, no MCLK, and its
// channel/enable straps are hard-tied by a divider, so there is no amp-enable
// GPIO either. The pins live in sound.cpp (PIN_MCK -1, PIN_BCK 0, PIN_WS 18,
// PIN_DOUT 17) because that is where every other board's speaker pins are.
// GPIO0 is shared with BOOT — the vendor wiring puts BCLK there and accepts it.

// ---- What the UI thinks the screen is -------------------------------------
//
// Same arrangement as the CrowPanel 7: the app renders at PANEL / SCALE and
// the blit scales it up. Scale 2 keeps the 96 KB frame in INTERNAL RAM, which
// is the fix for the PSRAM-write twitch measured on this core (see
// crowpanel7_board.h's note). Scale 1 is the -native build's escape hatch.
#ifndef CROWPANEL_SCALE
#define CROWPANEL_SCALE 2
#endif
#define SQW_BLIT_SCALE CROWPANEL_SCALE
#define SQW_LOGICAL_W (PANEL_W / SQW_BLIT_SCALE)   // 400 or 800
#define SQW_LOGICAL_H (PANEL_H / SQW_BLIT_SCALE)   // 240 or 480
#define SQW_BLIT_X0   0
#define SQW_BLIT_Y0   0
// The frame fits internal RAM only at scale 2.
#define CROWPANEL_FRAME_INTERNAL (CROWPANEL_SCALE >= 2)

// The raw touch ranges that make main.cpp's pre-calibration fit come out as
// the right affine map. The GT911 reports panel pixels, so this is a plain
// divide by the scale and no calibration is ever needed.
#define CROW_CAP_NX_MIN 0
#define CROW_CAP_NX_MAX PANEL_W
#define CROW_CAP_NY_MIN 0
#define CROW_CAP_NY_MAX PANEL_H
