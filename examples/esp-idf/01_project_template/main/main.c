#include <stdio.h>

#include "amoled_io.h"
#include "dev_display_lcd.h"
#include "esp_board_manager.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "project_template";

void app_main(void)
{
    amoled_print_board();
    i2c_master_bus_config_t i2c;
    const dev_display_lcd_config_t *lcd;
    ESP_ERROR_CHECK(amoled_i2c_config(&i2c));
    ESP_ERROR_CHECK(esp_board_manager_get_device_config("display_lcd", (void **)&lcd));
    printf("\nESP32-S3-Touch-AMOLED-1.8 project template\n");
    printf("This project is intentionally small but already uses ESP Board Manager.\n");
    printf("Board I2C: SDA=%d SCL=%d\n", i2c.sda_io_num, i2c.scl_io_num);
    printf("Display: %dx%d\n", lcd->lcd_width, lcd->lcd_height);

    ESP_LOGI(TAG, "Board selected. Initialize only the board services used by the application.");

    while (true) {
        ESP_LOGI(TAG, "template running");
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
