// SPDX-License-Identifier: Apache-2.0
// V1 uses the board descriptors with the original factory bus and reset policy.
#include "factory_board.h"
#include "esp_board_manager.h"
#include "esp_board_periph.h"
#include "esp_check.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_sh8601.h"
#include "esp_lcd_touch_ft5x06.h"
#include "esp_spiffs.h"
#include "esp_vfs_fat.h"
#include "dev_display_lcd.h"
#include "dev_lcd_touch.h"
#include "dev_fs_fat.h"
#include "periph_gpio.h"
#include "periph_i2s.h"
#include "periph_spi.h"

#ifndef CONFIG_ESP_BOARD_ESP32_S3_TOUCH_AMOLED_1_8
#error "Select esp32_s3_touch_amoled_1_8 before building the V1 factory firmware"
#endif

static const char *TAG = "factory_v1";
static i2c_master_bus_handle_t bus;
static esp_lcd_panel_io_handle_t lcd_io;
static sdmmc_card_t *card;

// Only start the two shared buses. Initializing all devices would also toggle
// expander resets, program the PMU and claim the full-duplex audio channels.
static esp_err_t start_buses(void)
{
    ESP_RETURN_ON_ERROR(esp_board_manager_prepare(), TAG, "board");
    i2c_master_bus_config_t *master;
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config("i2c_master", (void **)&master), TAG, "I2C");
    i2c_master_bus_config_t i2c = *master;
    i2c.i2c_port = I2C_NUM_1;
    i2c.glitch_ignore_cnt = 0;
    i2c.intr_priority = 0;
    i2c.flags.enable_internal_pullup = false;
    ESP_RETURN_ON_ERROR(esp_board_periph_override_config("i2c_master", &i2c, sizeof(i2c)), TAG, "I2C policy");
    ESP_RETURN_ON_ERROR(esp_board_periph_init("i2c_master"), TAG, "I2C init");
    ESP_RETURN_ON_ERROR(esp_board_periph_get_handle("i2c_master", (void **)&bus), TAG, "I2C handle");

    periph_spi_config_t *display;
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config("spi_display", (void **)&display), TAG, "SPI");
    periph_spi_config_t spi = *display;
    spi.spi_bus_config.max_transfer_sz = FACTORY_LCD_H_RES * FACTORY_LCD_V_RES * sizeof(uint16_t);
    ESP_RETURN_ON_ERROR(esp_board_periph_override_config("spi_display", &spi, sizeof(spi)), TAG, "SPI policy");
    return esp_board_periph_init("spi_display");
}

i2c_master_bus_handle_t factory_i2c_bus(void)
{
    return bus;
}

esp_err_t factory_audio_wiring(factory_audio_wiring_t *wiring)
{
    periph_i2s_config_t *audio;
    periph_gpio_config_t *pa;
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config("i2s_audio_out", (void **)&audio), TAG, "I2S");
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config("gpio_pa_control", (void **)&pa), TAG, "PA");
    // The session owns both channels and switches rates between playback and voice.
    *wiring = (factory_audio_wiring_t) {
        .i2s_port = I2S_NUM_1,
        .i2c_port = I2C_NUM_1,
        .pins = audio->i2s_cfg.std.gpio_cfg,
        .pa = pa->gpio_num,
    };
    return ESP_OK;
}

esp_err_t factory_brightness(int percent)
{
    if (!lcd_io) return ESP_ERR_INVALID_STATE;
    if (percent < 0 || percent > 100) return ESP_ERR_INVALID_ARG;
    const uint8_t level = percent * 255 / 100;
    return esp_lcd_panel_io_tx_param(lcd_io, 0x02005100, &level, 1);
}

// The original SH8601 uses a software reset and this power-on sequence.
static const sh8601_lcd_init_cmd_t commands[] = {
    {0x11, NULL, 0, 120},
    {0x44, (uint8_t[]){0x01, 0xd1}, 2, 0},
    {0x35, (uint8_t[]){0x00}, 1, 0},
    {0x53, (uint8_t[]){0x20}, 1, 10},
    {0x2a, (uint8_t[]){0x00, 0x00, 0x01, 0x6f}, 4, 0},
    {0x2b, (uint8_t[]){0x00, 0x00, 0x01, 0xbf}, 4, 0},
    {0x51, (uint8_t[]){0x00}, 1, 10},
    {0x29, NULL, 0, 10},
    {0x51, (uint8_t[]){0xff}, 1, 0},
};

static esp_err_t start_panel(esp_lcd_panel_handle_t *panel)
{
    dev_display_lcd_config_t *lcd;
    periph_spi_config_t *spi;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_config("display_lcd", (void **)&lcd), TAG, "LCD");
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config("spi_display", (void **)&spi), TAG, "SPI");
    esp_lcd_panel_io_spi_config_t io = lcd->sub_cfg.spi.io_spi_config;
    io.trans_queue_depth = 10;
    ESP_RETURN_ON_ERROR(esp_lcd_new_panel_io_spi(spi->spi_port, &io, &lcd_io), TAG, "LCD IO");
    const sh8601_vendor_config_t vendor = {
        .init_cmds = commands,
        .init_cmds_size = sizeof(commands) / sizeof(commands[0]),
        .flags.use_qspi_interface = true,
    };
    esp_lcd_panel_dev_config_t cfg = lcd->sub_cfg.spi.panel_config;
    cfg.vendor_config = (void *)&vendor;
    ESP_RETURN_ON_ERROR(esp_lcd_new_panel_sh8601(lcd_io, &cfg, panel), TAG, "panel");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_reset(*panel), TAG, "reset");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_init(*panel), TAG, "init");
    return esp_lcd_panel_disp_on_off(*panel, true);
}

static esp_err_t start_touch(lv_display_t *display)
{
    dev_lcd_touch_config_t *touch;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_config("lcd_touch", (void **)&touch), TAG, "FT3168");
    esp_lcd_panel_io_handle_t io;
    esp_lcd_panel_io_i2c_config_t cfg = ESP_LCD_TOUCH_IO_I2C_FT5x06_CONFIG();
    cfg.scl_speed_hz = touch->sub_cfg.i2c.io_i2c_config.scl_speed_hz;
    ESP_RETURN_ON_ERROR(esp_lcd_new_panel_io_i2c(bus, &cfg, &io), TAG, "touch IO");
    lvgl_port_touch_cfg_t input = { .disp = display };
    ESP_RETURN_ON_ERROR(esp_lcd_touch_new_i2c_ft5x06(io, &touch->touch_config, &input.handle), TAG, "touch");
    return lvgl_port_add_touch(&input) ? ESP_OK : ESP_FAIL;
}

lv_display_t *factory_display_start(const lvgl_port_cfg_t *config)
{
    esp_lcd_panel_handle_t panel;
    if (lvgl_port_init(config) != ESP_OK || start_buses() != ESP_OK || start_panel(&panel) != ESP_OK) {
        return NULL;
    }
    const lvgl_port_display_cfg_t cfg = {
        .io_handle = lcd_io, .panel_handle = panel,
        .buffer_size = FACTORY_LCD_H_RES * 10,
        .hres = FACTORY_LCD_H_RES, .vres = FACTORY_LCD_V_RES,
        .color_format = LV_COLOR_FORMAT_RGB565,
        .flags = { .sw_rotate = true, .swap_bytes = true },
    };
    const lvgl_port_display_rgb_cfg_t rgb = {0};
    lv_display_t *display = lvgl_port_add_disp_rgb(&cfg, &rgb);
    if (!display || start_touch(display) != ESP_OK || factory_brightness(100) != ESP_OK) return NULL;
    return display;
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
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_config("fs_sdcard", (void **)&sd), TAG, "SD");
    const dev_fs_fat_sdmmc_pins_t *pins = &sd->sub_cfg.sdmmc.pins;
    // Keep the default host frequency and external pulls used by the V1 app.
    const sdmmc_host_t host = SDMMC_HOST_DEFAULT();
    const sdmmc_slot_config_t slot = {
        .clk = pins->clk, .cmd = pins->cmd, .d0 = pins->d0, .d1 = pins->d1,
        .d2 = pins->d2, .d3 = pins->d3, .d4 = pins->d4, .d5 = pins->d5,
        .d6 = pins->d6, .d7 = pins->d7, .cd = pins->cd, .wp = pins->wp,
        .width = sd->sub_cfg.sdmmc.bus_width, .flags = 0,
    };
    const esp_vfs_fat_sdmmc_mount_config_t mount = {
        .format_if_mount_failed = false,
        .max_files = sd->vfs_config.max_files,
        .allocation_unit_size = sd->vfs_config.allocation_unit_size,
    };
    return esp_vfs_fat_sdmmc_mount(sd->mount_point, &host, &slot, &mount, &card);
}
