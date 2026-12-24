# For more information about build system see
# https://docs.espressif.com/projects/esp-idf/en/latest/api-guides/build-system.html
cmake_minimum_required(VERSION 3.16)
set(AMOLED_LVGL ON)
include("../../board/project.cmake")
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(bsp_quickstart)
