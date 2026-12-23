idf_component_register(SRCS "original.c"
    INCLUDE_DIRS "../../../include"
    REQUIRES esp_board_manager esp_lvgl_port esp_driver_i2c esp_driver_i2s sdmmc
    PRIV_REQUIRES gen_bmgr_codes esp_lcd_sh8601 esp_lcd_touch_ft5x06 fatfs spiffs)
