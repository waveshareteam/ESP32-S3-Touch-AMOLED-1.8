idf_component_register(SRCS "amoled_lvgl.c" INCLUDE_DIRS "."
    REQUIRES amoled_io esp_lvgl_port lvgl__lvgl
    PRIV_REQUIRES waveshare__waveshare_boards)
