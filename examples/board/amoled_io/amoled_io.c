#include "amoled_io.h"
#include "dev_audio_codec.h"
#include "dev_fs_fat.h"
#include "esp_board_device.h"
#include "esp_board_manager.h"
#include "esp_board_periph.h"
#include "esp_check.h"
#include "periph_i2s.h"
#include "waveshare_amoled_1_8_expander.h"

#ifndef CONFIG_ESP_BOARD_ESP32_S3_TOUCH_AMOLED_1_8
#error "Run idf.py bmgr -b esp32_s3_touch_amoled_1_8"
#endif

static const char *TAG = "amoled";

void amoled_print_board(void)
{
    esp_board_info_t info;
    ESP_ERROR_CHECK(esp_board_manager_get_board_info(&info));
    ESP_LOGI(TAG, "Board: %s (%s)", info.name, info.chip);
}

esp_err_t amoled_i2c_config(i2c_master_bus_config_t *config)
{
    const i2c_master_bus_config_t *master;
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config("i2c_master", (void **)&master), TAG, "I2C config");
    *config = *master;
    return ESP_OK;
}

esp_err_t amoled_i2c_start(i2c_master_bus_handle_t *bus)
{
    return esp_board_periph_ref_handle("i2c_master", (void **)bus);
}

// These diagnostics used I2C0 with internal pulls and a seven-cycle filter.
// Apply the override before the reset dependency takes its first bus reference.
esp_err_t amoled_diagnostic_bus(void)
{
    i2c_master_bus_config_t config;
    ESP_RETURN_ON_ERROR(amoled_i2c_config(&config), TAG, "probe bus");
    config.i2c_port = I2C_NUM_0;
    config.glitch_ignore_cnt = 7;
    config.flags.enable_internal_pullup = true;
    return esp_board_periph_override_config("i2c_master", &config, sizeof(config));
}

esp_err_t amoled_selected_revision(bool *v2)
{
    uint16_t address;
    ESP_RETURN_ON_ERROR(waveshare_amoled_1_8_touch_address(&address), TAG, "touch address");
    *v2 = address == ESP_LCD_TOUCH_IO_I2C_CST816S_ADDRESS;
    return ESP_OK;
}

esp_err_t amoled_probe_revision(bool *v2)
{
    ESP_RETURN_ON_ERROR(esp_board_device_init("display_touch_reset"), TAG, "touch probe");
    esp_err_t ret = amoled_selected_revision(v2);
    esp_err_t release = esp_board_device_deinit("display_touch_reset");
    return ret == ESP_OK ? release : ret;
}

esp_err_t amoled_mount_sd(sdmmc_card_t **card)
{
    ESP_RETURN_ON_ERROR(esp_board_device_init("fs_sdcard"), TAG, "SD mount");
    if (card) {
        dev_fs_fat_handle_t *fs;
        esp_err_t ret = esp_board_device_get_handle("fs_sdcard", (void **)&fs);
        if (ret != ESP_OK) {
            esp_board_device_deinit("fs_sdcard");
            return ret;
        }
        *card = fs->card;
    }
    return ESP_OK;
}

esp_err_t amoled_unmount_sd(void)
{
    return esp_board_device_deinit("fs_sdcard");
}

// The audio applications own a paired TX/RX channel and change rates during
// playback. Consume the wiring without also opening the board's two codecs.
esp_err_t amoled_audio_wiring(amoled_audio_wiring_t *wiring)
{
    const dev_audio_codec_config_t *dac;
    const periph_i2s_config_t *audio;
    ESP_RETURN_ON_ERROR(esp_board_device_get_config("audio_dac", (void **)&dac), TAG, "ES8311");
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config(dac->i2s_cfg.name, (void **)&audio), TAG, "I2S");
    *wiring = (amoled_audio_wiring_t) {
        .i2s_port = audio->port,
        .pins = audio->i2s_cfg.std.gpio_cfg,
        .address = dac->i2c_cfg.address,
        .frequency = dac->i2c_cfg.frequency,
        .pa = dac->codec_pa_cfg.pa_pin,
        .pa_active_low = dac->codec_pa_cfg.pa_active_low,
    };
    return ESP_OK;
}
