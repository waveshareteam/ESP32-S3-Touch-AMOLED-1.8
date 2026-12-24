idf_component_register(SRCS "amoled_io.c"
    INCLUDE_DIRS "."
    REQUIRES esp_board_manager gen_bmgr_codes esp_driver_i2c esp_driver_i2s fatfs
    PRIV_REQUIRES waveshare__waveshare_boards esp_lcd_touch_cst816s esp_lcd_touch_ft5x06
                  esp_io_expander_tca9554)
