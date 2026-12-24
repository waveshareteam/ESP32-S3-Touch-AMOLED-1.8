#pragma once

#define XPOWERS_CHIP_AXP2101

// Shared wiring verified against waveshare/waveshare_boards 0.3.9,
// esp32_s3_touch_amoled_1_8 (V1). Panel and touch selection stays in each sketch.
#define LCD_SDIO0 4
#define LCD_SDIO1 5
#define LCD_SDIO2 6
#define LCD_SDIO3 7
#define LCD_SCLK 11
#define LCD_CS 12
#define LCD_WIDTH 368
#define LCD_HEIGHT 448

// TOUCH
#define IIC_SDA 15
#define IIC_SCL 14
#define TP_INT 21

// ES8311
#define I2S_MCK_IO 16
#define I2S_BCK_IO 9
#define I2S_DI_IO 10
#define I2S_WS_IO 45
#define I2S_DO_IO 8

#define MCLKPIN I2S_MCK_IO
#define BCLKPIN I2S_BCK_IO
#define WSPIN I2S_WS_IO
#define DOPIN I2S_DI_IO
#define DIPIN I2S_DO_IO
#define PA                  46

// SD
const int SDMMC_CLK = 2;
const int SDMMC_CMD = 1;
const int SDMMC_DATA = 3;
