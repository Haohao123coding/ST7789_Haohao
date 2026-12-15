#include "st7789.h"
#include "st7789_port.h"
#include "st7789_type.h"

// Try

#define ST7789_TRY(expr)               \
    do{                                \
        ST7789_Status result = (expr); \
        if(result != ST7789_OK)        \
            return result;             \
    } while(0)

// Commands

#define ST7789_CMD_NOP      0x00U
#define ST7789_CMD_SWRESET  0x01U
#define ST7789_CMD_SLPIN    0x10U
#define ST7789_CMD_SLPOUT   0x11U
#define ST7789_CMD_NORON    0x13U
#define ST7789_CMD_INVOFF   0x20U
#define ST7789_CMD_INVON    0x21U
#define ST7789_CMD_DISPOFF  0x28U
#define ST7789_CMD_DISPON   0x29U
#define ST7789_CMD_CASET    0x2AU
#define ST7789_CMD_RASET    0x2BU
#define ST7789_CMD_RAMWR    0x2CU
#define ST7789_CMD_MADCTL   0x36U
#define ST7789_CMD_COLMOD   0x3AU

// MADCTL Bits

#define ST7789_MADCTL_MY    0x80U
#define ST7789_MADCTL_MX    0x40U
#define ST7789_MADCTL_MV    0x20U
#define ST7789_MADCTL_ML    0x10U
#define ST7789_MADCTL_BGR   0x08U
#define ST7789_MADCTL_MH    0x04U

// Screen Runtime Variables

static uint16_t width = ST7789_PANEL_WIDTH;
static uint16_t height = ST7789_PANEL_HEIGHT;

static uint16_t xOffset = ST7789_X_OFFSET;
static uint16_t yOffset = ST7789_Y_OFFSET;

static ST7789_Rotation rotation = ST7789_ROTATION_0;

static uint8_t txBuffer[ST7789_BUFFER_SIZE];

// Color

static inline void ST7789_EncodeColor(ST7789_Color color, uint8_t *data){
#if ST7789_PIXEL_FORMAT == ST7789_PIXEL_FORMAT_RGB565

    data[0] = (uint8_t)(color >> 8);
    data[1] = (uint8_t)color;

#elif ST7789_PIXEL_FORMAT == ST7789_PIXEL_FORMAT_RGB666

    data[0] = (uint8_t)((color >> 10) & 0xFCU);
    data[1] = (uint8_t)((color >> 4)  & 0xFCU);
    data[2] = (uint8_t)((color << 2)  & 0xFCU);

#endif
}

// SPI Send

static inline void ST7789_BeginWrite(void){
    ST7789_Port_SetCS(false);
}

static inline void ST7789_EndWrite(void){
    ST7789_Port_SetCS(true);
}

static ST7789_Status ST7789_WriteCommand(uint8_t cmd){
    ST7789_Port_SetDC(false);
    return ST7789_Port_Transmit(&cmd, 1);
}

static ST7789_Status ST7789_WriteData(const uint8_t *data, size_t len){
    ST7789_Port_SetDC(true);
    return ST7789_Port_Transmit(data, len);
}

static ST7789_Status ST7789_SendCommand(uint8_t cmd, const uint8_t *data, size_t len){
    if(data == NULL && len != 0) return ST7789_INVALID_PARAM;

    ST7789_BeginWrite();
    ST7789_Status status = ST7789_WriteCommand(cmd);
    if(status == ST7789_OK && len > 0){
        status = ST7789_WriteData(data, len);
    }
    ST7789_EndWrite();

    return status;
}

static inline ST7789_Status ST7789_SendCommandByte(uint8_t cmd, uint8_t data){
    return ST7789_SendCommand(cmd, &data, 1);
}

static inline ST7789_Status ST7789_SendCommandOnly(uint8_t cmd){
    return ST7789_SendCommand(cmd, NULL, 0);
}

// Display Control

ST7789_Status ST7789_SetInvert(bool enable){
    return ST7789_SendCommandOnly(enable ? ST7789_CMD_INVON : ST7789_CMD_INVOFF);
}

ST7789_Status ST7789_SetDisplay(bool enable){
    return ST7789_SendCommandOnly(enable ? ST7789_CMD_DISPON : ST7789_CMD_DISPOFF);
}

ST7789_Status ST7789_SetSleep(bool enable){
    ST7789_TRY(ST7789_SendCommandOnly(enable ? ST7789_CMD_SLPIN : ST7789_CMD_SLPOUT));
    ST7789_Port_Delay(120);
    return ST7789_OK;
}

ST7789_Status ST7789_SetRotation(ST7789_Rotation r){
    uint8_t madctl;

    switch(r){
        case ST7789_ROTATION_0:
            madctl = 0x00U;
            break;

        case ST7789_ROTATION_90:
            madctl = ST7789_MADCTL_MX | ST7789_MADCTL_MV;
            break;

        case ST7789_ROTATION_180:
            madctl = ST7789_MADCTL_MX | ST7789_MADCTL_MY;
            break;

        case ST7789_ROTATION_270:
            madctl = ST7789_MADCTL_MY | ST7789_MADCTL_MV;
            break;

        default:
            return ST7789_INVALID_PARAM;
    }

#if ST7789_COLOR_BGR
    madctl |= ST7789_MADCTL_BGR;
#endif

    ST7789_TRY(ST7789_SendCommandByte(ST7789_CMD_MADCTL, madctl));

    rotation = r;

    if(r == ST7789_ROTATION_90 ||
       r == ST7789_ROTATION_270){
        width   = ST7789_PANEL_HEIGHT;
        height  = ST7789_PANEL_WIDTH;
        xOffset = ST7789_Y_OFFSET;
        yOffset = ST7789_X_OFFSET;
    }else{
        width   = ST7789_PANEL_WIDTH;
        height  = ST7789_PANEL_HEIGHT;
        xOffset = ST7789_X_OFFSET;
        yOffset = ST7789_Y_OFFSET;
    }

    return ST7789_OK;
}

// Display Information

uint16_t ST7789_GetWidth(void)           { return width; }
uint16_t ST7789_GetHeight(void)          { return height; }
ST7789_Rotation ST7789_GetRotation(void) { return rotation; }

// Initialization

static ST7789_Status ST7789_Reset(void){

#if ST7789_USE_RST

    ST7789_Port_SetRST(true);
    ST7789_Port_Delay(10);

    ST7789_Port_SetRST(false);
    ST7789_Port_Delay(20);

    ST7789_Port_SetRST(true);
    ST7789_Port_Delay(120);

    return ST7789_OK;

#else

    ST7789_TRY(ST7789_SendCommandOnly(ST7789_CMD_SWRESET));
    ST7789_Port_Delay(120);
    return ST7789_OK;

#endif
}

ST7789_Status ST7789_Init(void){
    // Set initial GPIO levels
    ST7789_Port_SetCS(true);
    ST7789_Port_SetDC(true);

    // Send Commands
    ST7789_TRY(ST7789_Reset());                                                 // Reset
    ST7789_TRY(ST7789_SetSleep(false));                                         // Exit Sleep Mode
    ST7789_TRY(ST7789_SendCommandByte(ST7789_CMD_COLMOD, ST7789_PIXEL_FORMAT)); // Set pixel format
    ST7789_TRY(ST7789_SetRotation(ST7789_DEFAULT_ROTATION));                    // Set display rotation
    ST7789_TRY(ST7789_SetInvert(ST7789_INVERT_COLOR));                          // Set display inversion
    ST7789_TRY(ST7789_SendCommandOnly(ST7789_CMD_NORON));                       // Normal display mode
    ST7789_TRY(ST7789_FillScreen(ST7789_BLACK));                                // Clear display memory
    ST7789_TRY(ST7789_SetDisplay(true));                                        // Display ON

    return ST7789_OK;
}

// Address Window

static ST7789_Status ST7789_SetAddressWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1){
    if(x0 > x1 || y0 > y1 || x1 >= width || y1 >= height){
        return ST7789_INVALID_PARAM;
    }

    x0 += xOffset;
    x1 += xOffset;
    y0 += yOffset;
    y1 += yOffset;

    const uint8_t colData[] = {x0 >> 8, x0 & 0xFF, x1 >> 8, x1 & 0xFF};
    const uint8_t rowData[] = {y0 >> 8, y0 & 0xFF, y1 >> 8, y1 & 0xFF};

    ST7789_TRY(ST7789_WriteCommand(ST7789_CMD_CASET));
    ST7789_TRY(ST7789_WriteData(colData, sizeof(colData)));

    ST7789_TRY(ST7789_WriteCommand(ST7789_CMD_RASET));
    ST7789_TRY(ST7789_WriteData(rowData, sizeof(rowData)));

    return ST7789_WriteCommand(ST7789_CMD_RAMWR);
}

// Pixel Write

static ST7789_Status ST7789_WriteColor(ST7789_Color color, uint32_t count){
    if(count == 0) return ST7789_OK;

    uint32_t capacity = sizeof(txBuffer) / ST7789_BYTES_PER_PIXEL;
    uint32_t pixels = count > capacity ? capacity : count;

    // Prepare the pixel buffer
    for(uint32_t i = 0; i < pixels; i++){
        ST7789_EncodeColor(color, &txBuffer[i * ST7789_BYTES_PER_PIXEL]);
    }

    // Transmit pixel data in chunks
    while(count > 0){
        uint32_t chunk = count > capacity ? capacity : count;
        ST7789_TRY(ST7789_WriteData(txBuffer, chunk * ST7789_BYTES_PER_PIXEL));
        count -= chunk;
    }

    return ST7789_OK;
}

// Basic Graphics

ST7789_Status ST7789_DrawPixel(int16_t x, int16_t y, ST7789_Color color){
    if(x < 0 || y < 0 || x >= width || y >= height){
        return ST7789_INVALID_PARAM;
    }

    uint8_t data[ST7789_BYTES_PER_PIXEL];
    ST7789_EncodeColor(color, data);

    ST7789_BeginWrite();
    ST7789_Status status = ST7789_SetAddressWindow(x, y, x, y);
    if(status == ST7789_OK){
        status = ST7789_WriteData(data, sizeof(data));
    }
    ST7789_EndWrite();

    return status;
}

ST7789_Status ST7789_FillRect(int16_t x, int16_t y, uint16_t w, uint16_t h, ST7789_Color color){
    if(w == 0 || h == 0) return ST7789_OK;

    int32_t x0 = x;
    int32_t y0 = y;
    int32_t x1 = (int32_t)x + w - 1;
    int32_t y1 = (int32_t)y + h - 1;

    // Check if the rectangle is completely outside the screen
    if(x1 < 0 || y1 < 0 || x0 >= width || y0 >= height){
        return ST7789_OK;
    }

    // Clip the rectangle to the screen
    if(x0 < 0) x0 = 0;
    if(y0 < 0) y0 = 0;
    if(x1 >= width)  x1 = width - 1;
    if(y1 >= height) y1 = height - 1;

    // Calculate the actual number of pixels
    uint32_t count = (uint32_t)(x1 - x0 + 1) * (uint32_t)(y1 - y0 + 1);

    ST7789_BeginWrite();
    ST7789_Status status = ST7789_SetAddressWindow(x0, y0, x1, y1);
    if(status == ST7789_OK){
        status = ST7789_WriteColor(color, count);
    }
    ST7789_EndWrite();

    return status;
}

ST7789_Status ST7789_FillScreen(ST7789_Color color){
    return ST7789_FillRect(0, 0, width, height, color);
}
