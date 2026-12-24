#pragma once
#include "esp_lvgl_port.h"

#ifdef __cplusplus
extern "C" {
#endif

lv_display_t *amoled_lvgl_start(const lvgl_port_cfg_t *config, unsigned buffer_lines, bool align_v1);
esp_err_t amoled_brightness(int percent);

#ifdef __cplusplus
}
#endif
