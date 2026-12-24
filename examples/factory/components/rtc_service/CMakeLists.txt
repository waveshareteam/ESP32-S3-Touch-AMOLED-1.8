idf_component_register(
    SRCS "rtc_service.c"
    INCLUDE_DIRS "include"
    REQUIRES
        board_io
        esp_driver_i2c
        waveshare__pcf85063a
)
