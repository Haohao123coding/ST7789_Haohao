#ifndef ST7789_CONFIG_H
#define ST7789_CONFIG_H

#include "main.h"

// Port

#define ST7789_PORT_STM32_HAL1 1
#define ST7789_PORT_STM32_HAL2 2

#define ST7789_PORT      ST7789_PORT_STM32_HAL2

// Pins

#define ST7789_USE_CS    1
#define ST7789_USE_RST   1

#if ST7789_USE_CS
#define ST7789_CS_PORT   CS_PORT
#define ST7789_CS_PIN    CS_PIN
#endif

#if ST7789_USE_RST
#define ST7789_RST_PORT  RST_PORT
#define ST7789_RST_PIN   RST_PIN
#endif

#define ST7789_DC_PORT   DC_PORT
#define ST7789_DC_PIN    DC_PIN

// DMA

#define ST7789_USE_DMA          0

// SPI Transmit

#if ST7789_PORT == ST7789_PORT_STM32_HAL1

#define ST7789_SPI_HANDLE         (&hspi1)

#elif ST7789_PORT == ST7789_PORT_STM32_HAL2

#define ST7789_SPI_HANDLE         (mx_spi1_gethandle())

#endif

#define ST7789_BUFFER_SIZE      4096
#define ST7789_SPI_TIMEOUT      1000

// Display Configuration

#define ST7789_PIXEL_FORMAT_RGB565  0x55U
#define ST7789_PIXEL_FORMAT_RGB666  0x66U

#define ST7789_PIXEL_FORMAT ST7789_PIXEL_FORMAT_RGB565

#define ST7789_PANEL_WIDTH       240U
#define ST7789_PANEL_HEIGHT      320U

#define ST7789_X_OFFSET          0U
#define ST7789_Y_OFFSET          0U

#define ST7789_DEFAULT_ROTATION  0U

#define ST7789_INVERT_COLOR      1
#define ST7789_COLOR_BGR         0

#endif // ST7789_CONFIG_H
