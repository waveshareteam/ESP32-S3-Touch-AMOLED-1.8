// The shared board pack has no CO5300/CST820 definition.
#include "bsp/esp-bsp.h"
#include "factory_board.h"

sdmmc_card_t **factory_card_slot(void)
{
    return &bsp_sdcard;
}

lv_display_t *factory_display_start(const lvgl_port_cfg_t *config)
{
    const bsp_display_cfg_t cfg = { .lvgl_port_cfg = *config };
    return bsp_display_start_with_config(&cfg);
}

esp_err_t factory_brightness(int percent)
{
    return bsp_display_brightness_set(percent);
}

i2c_master_bus_handle_t factory_i2c_bus(void)
{
    return bsp_i2c_get_handle();
}

esp_err_t factory_audio_wiring(factory_audio_wiring_t *wiring)
{
    *wiring = (factory_audio_wiring_t) {
        .i2s_port = CONFIG_BSP_I2S_NUM,
        .i2c_port = BSP_I2C_NUM,
        .pins = {
            .mclk = BSP_I2S_MCLK, .bclk = BSP_I2S_SCLK, .ws = BSP_I2S_LCLK,
            .dout = BSP_I2S_DOUT, .din = BSP_I2S_DSIN,
        },
        .pa = BSP_POWER_AMP_IO,
    };
    return bsp_i2c_init();
}

esp_err_t factory_spiffs_mount(void)
{
    return bsp_spiffs_mount();
}

esp_err_t factory_sdcard_mount(void)
{
    return bsp_sdcard_mount();
}
