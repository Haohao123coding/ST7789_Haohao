#include "st7789_port.h"
#include "st7789_type.h"

#if ST7789_PORT == ST7789_PORT_STM32_HAL1
typedef HAL_StatusTypeDef ST7789_HAL_Status;
#elif ST7789_PORT == ST7789_PORT_STM32_HAL2
typedef hal_status_t ST7789_HAL_Status;
#endif

static ST7789_Status ST7789_Port_ConvertStatus(ST7789_HAL_Status status){
    switch(status){
        case HAL_OK:      return ST7789_OK;
        case HAL_BUSY:    return ST7789_BUSY;
        case HAL_TIMEOUT: return ST7789_TIMEOUT;
        default:          return ST7789_ERROR;
    }
}

ST7789_Status ST7789_Port_Transmit(const uint8_t *data, size_t len){
    if(len == 0) return ST7789_OK;
    if(data == NULL) return ST7789_INVALID_PARAM;

    while(len > 0){
        uint16_t chunk = (len > ST7789_SPI_MAX_LEN)
                       ? ST7789_SPI_MAX_LEN
                       : (uint16_t)len;

        ST7789_HAL_Status status = HAL_SPI_Transmit(
            ST7789_SPI_HANDLE,
            ST7789_SPI_DATA(data),
            chunk,
            ST7789_SPI_TIMEOUT
        );

        if(status != HAL_OK) return ST7789_Port_ConvertStatus(status);

        data += chunk;
        len -= chunk;
    }

    return ST7789_OK;
}

#if ST7789_USE_DMA

ST7789_Status ST7789_Port_TransmitDMA(const uint8_t *data, size_t len){
    // ...
}

ST7789_Status ST7789_Port_WaitComplete(uint32_t timeout){
    // ...
}

#endif
