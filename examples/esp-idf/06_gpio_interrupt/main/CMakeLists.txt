idf_component_register(SRCS "gpio_interrupt_main.c" INCLUDE_DIRS "." REQUIRES amoled_io esp_driver_gpio)
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-error=shift-count-negative)
