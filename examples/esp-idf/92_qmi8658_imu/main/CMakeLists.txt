idf_component_register(SRCS "qmi8658_imu.c"
                    INCLUDE_DIRS "."
                    REQUIRES amoled_io qmi8658 esp_driver_i2c)
