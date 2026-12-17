// SquachWatch-CYD — which board's facts the shared RGB-panel stack gets.
//
// The esp_lcd RGB driver (rgb_panel.h), its blit (rgb_blit.h),
// its TFT_eSPI facade (rgb_display.h) and its backlight seam
// (rgb_backlight.h) are written once and speak a vocabulary of macros
// -- LCD_B0..R4, LCD_DE/VSYNC/HSYNC/PCLK, the porches, PIN_I2C_*, SQW_BLIT_*
// -- that a board header supplies. Two boards speak it:
//
//   CROWPANEL7  Elecrow CrowPanel ADVANCE 7.0  -> crowpanel7_board.h
//   FNK0115Q    Freenove ESP32-S3 Display 5.0" -> fnk0115q_board.h
//
// Everything in the shared stack includes THIS header and never names a
// board, so a third RGB panel only needs its own board header.
#pragma once

#if defined(FNK0115Q)
#include "fnk0115q_board.h"
#else
#include "crowpanel7_board.h"
#endif
