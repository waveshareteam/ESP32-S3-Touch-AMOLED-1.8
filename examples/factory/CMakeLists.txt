cmake_minimum_required(VERSION 3.16)

set(IDF_TARGET esp32s3)
set(AMOLED_LVGL ON)
set(AMOLED_FACTORY_ROOT "${CMAKE_CURRENT_LIST_DIR}")
include("../board/project.cmake")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(esp32-s3-touch-amoled-1-8-brookesia-v2)

include("${CMAKE_CURRENT_LIST_DIR}/compiler.cmake")
