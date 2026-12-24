#pragma once

#include "driver/i2c_master.h"
#include "driver/i2s_std.h"
#include "sdmmc_cmd.h"

#ifdef __cplusplus
extern "C" {
#endif

void amoled_print_board(void);
esp_err_t amoled_i2c_config(i2c_master_bus_config_t *config);
esp_err_t amoled_i2c_start(i2c_master_bus_handle_t *bus);
esp_err_t amoled_selected_revision(bool *v2);
esp_err_t amoled_probe_revision(bool *v2);
esp_err_t amoled_diagnostic_bus(void);
esp_err_t amoled_mount_sd(sdmmc_card_t **card);
esp_err_t amoled_unmount_sd(void);

typedef struct {
    int i2s_port;
    i2s_std_gpio_config_t pins;
    uint8_t address;
    uint32_t frequency;
    gpio_num_t pa;
    bool pa_active_low;
} amoled_audio_wiring_t;

esp_err_t amoled_audio_wiring(amoled_audio_wiring_t *wiring);

#ifdef __cplusplus
}
#endif
