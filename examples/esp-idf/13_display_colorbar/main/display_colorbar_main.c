#include "amoled_io.h"
#include "dev_display_lcd.h"
#include "esp_board_device.h"
#include "esp_board_periph.h"
#include "esp_attr.h"
#include "esp_lcd_panel_ops.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "periph_spi.h"

#define LCD_H_RES 368
#define LCD_V_RES 448
#define LCD_BITS_PER_PIXEL 16
#define COLOR_BAR_COUNT 8
#define DRAW_STRIPE_HEIGHT 16

static const char *TAG = "display_colorbar";
static DMA_ATTR uint16_t color_bar_buffer[LCD_H_RES * DRAW_STRIPE_HEIGHT];

static void draw_color_bars(esp_lcd_panel_handle_t panel)
{
    static const uint16_t colors[COLOR_BAR_COUNT] = {
        0xFFFF,
        0xFFE0,
        0x07FF,
        0x07E0,
        0xF81F,
        0xF800,
        0x001F,
        0x0000,
    };

    for (int y = 0; y < DRAW_STRIPE_HEIGHT; y++) {
        for (int x = 0; x < LCD_H_RES; x++) {
            const uint16_t color = colors[(x * COLOR_BAR_COUNT) / LCD_H_RES];
            color_bar_buffer[y * LCD_H_RES + x] = SPI_SWAP_DATA_TX(color, LCD_BITS_PER_PIXEL);
        }
    }

    for (int y = 0; y < LCD_V_RES; y += DRAW_STRIPE_HEIGHT) {
        ESP_ERROR_CHECK(esp_lcd_panel_draw_bitmap(
            panel, 0, y, LCD_H_RES, y + DRAW_STRIPE_HEIGHT, color_bar_buffer));
    }
}

void app_main(void)
{
    ESP_ERROR_CHECK(amoled_diagnostic_bus());
    const periph_spi_config_t *defaults;
    ESP_ERROR_CHECK(esp_board_periph_get_config("spi_display", (void **)&defaults));
    periph_spi_config_t spi = *defaults;
    spi.spi_bus_config.max_transfer_sz = sizeof(color_bar_buffer);
    ESP_ERROR_CHECK(esp_board_periph_override_config("spi_display", &spi, sizeof(spi)));
    ESP_ERROR_CHECK(esp_board_device_init("display_lcd"));
    dev_display_lcd_handles_t *lcd;
    ESP_ERROR_CHECK(esp_board_device_get_handle("display_lcd", (void **)&lcd));
    ESP_LOGI(TAG, "Drawing RGB565 color bars");
    draw_color_bars(lcd->panel_handle);

    while (true) {
        vTaskDelay(pdMS_TO_TICKS(10000));
    }
}
