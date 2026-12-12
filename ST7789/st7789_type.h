#ifndef ST7789_TYPE_H
#define ST7789_TYPE_H

#include <stdint.h>

typedef enum {
    ST7789_OK            = 0,
    ST7789_ERROR         = 1,
    ST7789_BUSY          = 2,
    ST7789_TIMEOUT       = 3,
    ST7789_INVALID_PARAM = 4,
    ST7789_NOT_SUPPORTED = 5
} ST7789_Status;

typedef uint16_t ST7789_Color;

typedef enum {
    ST7789_ROTATION_0 = 0,
    ST7789_ROTATION_90,
    ST7789_ROTATION_180,
    ST7789_ROTATION_270
} ST7789_Rotation;

#endif // ST7789_TYPE_H
