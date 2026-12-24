#include "amoled_io.h"
#include "amoled_lvgl.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lv_demos.h"
#include "lvgl.h"

static const char *TAG = "lvgl_demo_v9";

void app_main(void)
{
    ESP_LOGI(TAG, "Starting LVGL v9 demo through ESP Board Manager");

    const lvgl_port_cfg_t port = ESP_LVGL_PORT_INIT_CONFIG();
    lv_display_t *display = amoled_lvgl_start(&port, 100, true);
    if (display == NULL) {
        ESP_LOGE(TAG, "display start failed");
        return;
    }
    ESP_ERROR_CHECK(amoled_brightness(85));

    if (lvgl_port_lock(0)) {
        lv_demo_widgets();
        lvgl_port_unlock();
    } else {
        ESP_LOGE(TAG, "failed to lock LVGL");
    }

    while (true) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
