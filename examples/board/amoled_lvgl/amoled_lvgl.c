#include "amoled_lvgl.h"
#include "dev_display_lcd.h"
#include "dev_lcd_touch.h"
#include "esp_board_device.h"
#include "esp_check.h"
#include "waveshare_amoled.h"
#include "amoled_io.h"

static const char *TAG = "amoled_lvgl";
static dev_display_lcd_handles_t *lcd;

esp_err_t amoled_brightness(int percent)
{
    if (!lcd) return ESP_ERR_INVALID_STATE;
    if (percent < 0 || percent > 100) return ESP_ERR_INVALID_ARG;
    return waveshare_amoled_set_brightness(lcd->io_handle, percent);
}

static void align_update(lv_event_t *event)
{
    lv_area_t *area = lv_event_get_param(event);
    area->x1 &= ~1;
    area->y1 &= ~1;
    area->x2 |= 1;
    area->y2 |= 1;
}

lv_display_t *amoled_lvgl_start(const lvgl_port_cfg_t *config, unsigned buffer_lines, bool align_v1)
{
    const dev_display_lcd_config_t *panel;
    dev_lcd_touch_handles_t *touch;
    bool v2;
    // Both devices share the reset/probe and revision-aware AXP2101 dependency.
    // Leave the SD card and audio devices closed until their clients need them.
    if (lvgl_port_init(config) != ESP_OK ||
        esp_board_device_init("display_lcd") != ESP_OK ||
        esp_board_device_get_handle("display_lcd", (void **)&lcd) != ESP_OK ||
        esp_board_device_get_config("display_lcd", (void **)&panel) != ESP_OK ||
        amoled_selected_revision(&v2) != ESP_OK) {
        return NULL;
    }
    const lvgl_port_display_cfg_t cfg = {
        .io_handle = lcd->io_handle,
        .panel_handle = lcd->panel_handle,
        .buffer_size = panel->lcd_width * buffer_lines,
        .hres = panel->lcd_width, .vres = panel->lcd_height,
        .color_format = LV_COLOR_FORMAT_RGB565,
        .flags = { .sw_rotate = true, .swap_bytes = true },
    };
    // QSPI transfer completion comes from panel IO, not an RGB VSYNC signal.
    lv_display_t *display = lvgl_port_add_disp(&cfg);
    if (!display) return NULL;
    if (v2 || align_v1) {
        if (!lvgl_port_lock(0)) return NULL;
        lv_display_add_event_cb(display, align_update, LV_EVENT_INVALIDATE_AREA, NULL);
        lvgl_port_unlock();
    }
    if (esp_board_device_init("lcd_touch") != ESP_OK ||
        esp_board_device_get_handle("lcd_touch", (void **)&touch) != ESP_OK) {
        return NULL;
    }
    const lvgl_port_touch_cfg_t input = { .disp = display, .handle = touch->touch_handle };
    if (!lvgl_port_add_touch(&input) || amoled_brightness(100) != ESP_OK) return NULL;
    ESP_LOGI(TAG, "Panel %ux%u, %s", panel->lcd_width, panel->lcd_height, v2 ? "V2" : "V1");
    return display;
}
