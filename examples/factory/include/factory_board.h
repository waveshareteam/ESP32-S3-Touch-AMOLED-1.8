#pragma once

#include "driver/i2c_master.h"
#include "driver/i2s_std.h"
#include "esp_lvgl_port.h"
#include "sdmmc_cmd.h"

#ifdef __cplusplus
extern "C" {
#endif

#define FACTORY_LCD_H_RES 368
#define FACTORY_LCD_V_RES 448
#define FACTORY_SPIFFS_MOUNT_POINT "/spiffs"
#define FACTORY_SD_MOUNT_POINT "/sdcard"

lv_display_t *factory_display_start(const lvgl_port_cfg_t *config);
esp_err_t factory_brightness(int percent);
i2c_master_bus_handle_t factory_i2c_bus(void);
i2c_master_dev_handle_t factory_pmu_device(void);
esp_err_t factory_spiffs_mount(void);
esp_err_t factory_sdcard_mount(void);
sdmmc_card_t **factory_card_slot(void);
#define factory_sdcard (*factory_card_slot())

#ifdef __cplusplus
}
#endif
