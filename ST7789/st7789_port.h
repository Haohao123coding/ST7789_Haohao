#ifndef ST7789_PORT_H
#define ST7789_PORT_H

#include "main.h"
#include "st7789_config.h"
#include "st7789_type.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

// Port Check

#if !defined(ST7789_PORT) || \
    !defined(ST7789_PORT_STM32_HAL1) || \
    !defined(ST7789_PORT_STM32_HAL2)
#error "Missing ST7789 port configuration"
#endif

#if ST7789_PORT != ST7789_PORT_STM32_HAL1 && \
    ST7789_PORT != ST7789_PORT_STM32_HAL2
#error "Unsupported ST7789 port"
#endif

// SPI Transmit

#define ST7789_SPI_MAX_LEN 65535U

#if ST7789_PORT == ST7789_PORT_STM32_HAL1

#define ST7789_SPI_DATA(p) ((uint8_t *)(p))

#if ST7789_USE_DMA
#define ST7789_SPI_IDLE    HAL_SPI_STATE_READY
#endif

#elif ST7789_PORT == ST7789_PORT_STM32_HAL2

#define ST7789_SPI_DATA(p) ((const void *)(p))

#if ST7789_USE_DMA
#define ST7789_SPI_IDLE    HAL_SPI_STATE_IDLE
#endif

#endif

ST7789_Status ST7789_Port_Transmit(const uint8_t *data, size_t len);

#if ST7789_USE_DMA
ST7789_Status ST7789_Port_TransmitDMA(const uint8_t *data, size_t len);
ST7789_Status ST7789_Port_WaitComplete(uint32_t timeout);
#endif


// Pin States

// CS:  false = Selected, true = Deselected
// RST: false = Reset,    true = Normal
// DC:  false = Command,  true = Data

#if ST7789_PORT == ST7789_PORT_STM32_HAL1

#define ST7789_GPIO_RESET  GPIO_PIN_RESET
#define ST7789_GPIO_SET    GPIO_PIN_SET

#elif ST7789_PORT == ST7789_PORT_STM32_HAL2

#define ST7789_GPIO_RESET  HAL_GPIO_PIN_RESET
#define ST7789_GPIO_SET    HAL_GPIO_PIN_SET

#endif // ST7789_PORT

// Pin Operations

static inline void ST7789_Port_SetCS(bool level){
#if ST7789_USE_CS
    HAL_GPIO_WritePin(
        ST7789_CS_PORT,
        ST7789_CS_PIN,
        level ? ST7789_GPIO_SET : ST7789_GPIO_RESET
    );
#else
    (void)level;
#endif
}

static inline void ST7789_Port_SetRST(bool level){
#if ST7789_USE_RST
    HAL_GPIO_WritePin(
        ST7789_RST_PORT,
        ST7789_RST_PIN,
        level ? ST7789_GPIO_SET : ST7789_GPIO_RESET
    );
#else
    (void)level;
#endif
}

static inline void ST7789_Port_SetDC(bool level){
    HAL_GPIO_WritePin(
        ST7789_DC_PORT,
        ST7789_DC_PIN,
        level ? ST7789_GPIO_SET : ST7789_GPIO_RESET
    );
}

static inline void ST7789_Port_Delay(uint32_t ms){
    HAL_Delay(ms);
}

#endif // ST7789_PORT_H
