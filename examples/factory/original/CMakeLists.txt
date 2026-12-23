cmake_minimum_required(VERSION 3.16)

set(IDF_TARGET esp32s3)
set(SDKCONFIG_DEFAULTS
    "${CMAKE_CURRENT_LIST_DIR}/components/gen_bmgr_codes/board_manager.defaults"
    "${CMAKE_CURRENT_LIST_DIR}/../sdkconfig.defaults"
    "${CMAKE_CURRENT_LIST_DIR}/sdkconfig.defaults")
set(EXTRA_COMPONENT_DIRS "${CMAKE_CURRENT_LIST_DIR}/../components")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(esp32-s3-touch-amoled-1-8-brookesia-original)

include("${CMAKE_CURRENT_LIST_DIR}/../compiler.cmake")
