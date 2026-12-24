idf_component_register(SRCS "factory_board.c"
    INCLUDE_DIRS "../../include"
    REQUIRES amoled_lvgl
    PRIV_REQUIRES gen_bmgr_codes fatfs spiffs)
