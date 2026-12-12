#ifndef ST7789_H
#define ST7789_H

#include <stdint.h>
#include <stdbool.h>
#include "st7789_type.h"

// Colors

#define ST7789_BLACK    0x0000U
#define ST7789_WHITE    0xFFFFU
#define ST7789_RED      0xF800U
#define ST7789_GREEN    0x07E0U
#define ST7789_BLUE     0x001FU
#define ST7789_YELLOW   0xFFE0U
#define ST7789_CYAN     0x07FFU
#define ST7789_MAGENTA  0xF81FU

#define ST7789_RGB565(r, g, b) \
    ((uint16_t)((((uint16_t)(r) & 0xF8U) << 8) | \
                (((uint16_t)(g) & 0xFCU) << 3) | \
                (((uint16_t)(b) & 0xF8U) >> 3)))

// Display Control

ST7789_Status ST7789_SetInvert(bool enable);
ST7789_Status ST7789_SetDisplay(bool enable);
ST7789_Status ST7789_SetSleep(bool enable);
ST7789_Status ST7789_SetRotation(ST7789_Rotation rotation);

// Initialization

ST7789_Status ST7789_Init(void);

// Display Information

uint16_t ST7789_GetWidth(void);
uint16_t ST7789_GetHeight(void);
ST7789_Rotation ST7789_GetRotation(void);

// Basic Graphics

ST7789_Status ST7789_DrawPixel(int16_t x, int16_t y, ST7789_Color color);
ST7789_Status ST7789_FillRect(int16_t x, int16_t y, uint16_t w, uint16_t h, ST7789_Color color);
ST7789_Status ST7789_FillScreen(ST7789_Color color);

#endif // ST7789_H
