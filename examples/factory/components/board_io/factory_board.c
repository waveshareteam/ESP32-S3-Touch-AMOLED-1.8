// SPDX-License-Identifier: Apache-2.0
#include "factory_board.h"
#include "amoled_lvgl.h"
#include "esp_board_device.h"
#include "esp_board_periph.h"
#include "dev_fs_fat.h"
#include "esp_check.h"
#include "esp_spiffs.h"
#include "esp_vfs_fat.h"
#include "power_manager.h"

static const char *TAG = "factory_board";
static sdmmc_card_t *card;

lv_display_t *factory_display_start(const lvgl_port_cfg_t *config)
{
    // Ten scan lines keep each RGB565 flush at 7,360 bytes.
    return amoled_lvgl_start(config, 10, false);
}

esp_err_t factory_brightness(int percent)
{
    return amoled_brightness(percent);
}

// The display dependencies keep these handles alive for the launcher lifetime.
i2c_master_bus_handle_t factory_i2c_bus(void)
{
    i2c_master_bus_handle_t bus;
    return esp_board_periph_get_handle("i2c_master", (void **)&bus) == ESP_OK ? bus : NULL;
}

i2c_master_dev_handle_t factory_pmu_device(void)
{
    power_manager_handle_t *power;
    if (esp_board_device_get_handle("axp2101_power_manager", (void **)&power) != ESP_OK) {
        return NULL;
    }
    return power->pm_handle;
}

esp_err_t factory_spiffs_mount(void)
{
    const esp_vfs_spiffs_conf_t config = {
        .base_path = FACTORY_SPIFFS_MOUNT_POINT, .partition_label = "storage", .max_files = 5,
    };
    ESP_RETURN_ON_ERROR(esp_vfs_spiffs_register(&config), TAG, "SPIFFS");
    size_t total, used;
    return esp_spiffs_info(config.partition_label, &total, &used);
}

sdmmc_card_t **factory_card_slot(void)
{
    return &card;
}

esp_err_t factory_sdcard_mount(void)
{
    dev_fs_fat_config_t *sd;
    ESP_RETURN_ON_ERROR(esp_board_device_get_config("fs_sdcard", (void **)&sd), TAG, "SD");
    const dev_fs_fat_sdmmc_pins_t *pins = &sd->sub_cfg.sdmmc.pins;
    // storage_service owns the mount and must observe the original FatFS
    // unmount result to manage active leases and recover a failed ejection.
    sdmmc_host_t host = SDMMC_HOST_DEFAULT();
    host.slot = sd->sub_cfg.sdmmc.slot;
    host.max_freq_khz = sd->frequency;
    const sdmmc_slot_config_t slot = {
        .clk = pins->clk, .cmd = pins->cmd, .d0 = pins->d0, .d1 = pins->d1,
        .d2 = pins->d2, .d3 = pins->d3, .d4 = pins->d4, .d5 = pins->d5,
        .d6 = pins->d6, .d7 = pins->d7, .cd = pins->cd, .wp = pins->wp,
        .width = sd->sub_cfg.sdmmc.bus_width, .flags = sd->sub_cfg.sdmmc.slot_flags,
    };
    const esp_vfs_fat_sdmmc_mount_config_t mount = {
        .format_if_mount_failed = sd->vfs_config.format_if_mount_failed,
        .max_files = sd->vfs_config.max_files,
        .allocation_unit_size = sd->vfs_config.allocation_unit_size,
    };
    return esp_vfs_fat_sdmmc_mount(sd->mount_point, &host, &slot, &mount, &card);
}
