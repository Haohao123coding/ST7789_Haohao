#ifndef ST7789_H
#define ST7789_H

#include <stdint.h>
#include <stdbool.h>
#include "st7789_type.h"

// Colors

#define ST7789_BLACK    ST7789_RGB(0,   0,   0)
#define ST7789_WHITE    ST7789_RGB(255, 255, 255)
#define ST7789_RED      ST7789_RGB(255, 0,   0)
#define ST7789_GREEN    ST7789_RGB(0,   255, 0)
#define ST7789_BLUE     ST7789_RGB(0,   0,   255)
#define ST7789_YELLOW   ST7789_RGB(255, 255, 0)
#define ST7789_CYAN     ST7789_RGB(0,   255, 255)
#define ST7789_MAGENTA  ST7789_RGB(255, 0,   255)

#define ST7789_RGB565(r, g, b) \
    ((uint16_t)((((uint16_t)(r) & 0xF8U) << 8) | \
                (((uint16_t)(g) & 0xFCU) << 3) | \
                (((uint16_t)(b) & 0xF8U) >> 3)))

#define ST7789_RGB666(r, g, b) \
    ((uint32_t)((((uint32_t)(r) & 0xFCU) << 10) | \
                (((uint32_t)(g) & 0xFCU) << 4)  | \
                (((uint32_t)(b) & 0xFCU) >> 2)))

#if ST7789_PIXEL_FORMAT == ST7789_PIXEL_FORMAT_RGB565

#define ST7789_RGB(r, g, b) ST7789_RGB565(r, g, b)

#elif ST7789_PIXEL_FORMAT == ST7789_PIXEL_FORMAT_RGB666

#define ST7789_RGB(r, g, b) ST7789_RGB666(r, g, b)

#endif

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
