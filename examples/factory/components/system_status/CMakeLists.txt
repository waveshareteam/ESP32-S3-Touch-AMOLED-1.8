idf_component_register(
    SRCS "system_status.cpp"
    INCLUDE_DIRS "include"
    REQUIRES
        brookesia_core
        board_io
        esp_driver_i2c
        esp_event
        esp_netif
        esp_wifi
        lwip
        nvs_flash
        rtc_service
)

target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-missing-field-initializers)
