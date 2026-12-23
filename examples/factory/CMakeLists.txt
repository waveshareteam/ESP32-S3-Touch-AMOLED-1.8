cmake_minimum_required(VERSION 3.16)

set(IDF_TARGET esp32s3)
set(SDKCONFIG_DEFAULTS "sdkconfig.defaults" "v2/sdkconfig.defaults")
set(EXTRA_COMPONENT_DIRS "${CMAKE_CURRENT_LIST_DIR}/v2/board_io")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(esp32-s3-touch-amoled-1-8-brookesia-v2)

include("${CMAKE_CURRENT_LIST_DIR}/compiler.cmake")
