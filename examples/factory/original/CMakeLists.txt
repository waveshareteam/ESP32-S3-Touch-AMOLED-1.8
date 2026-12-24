cmake_minimum_required(VERSION 3.16)

set(IDF_TARGET esp32s3)
set(AMOLED_LVGL ON)
get_filename_component(AMOLED_FACTORY_ROOT "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
# Do not pick up the other build's generated board sources.
file(GLOB factory_components "${AMOLED_FACTORY_ROOT}/components/*")
foreach(component IN LISTS factory_components)
    if(EXISTS "${component}/CMakeLists.txt" AND NOT component MATCHES "/gen_bmgr_codes$")
        list(APPEND EXTRA_COMPONENT_DIRS "${component}")
    endif()
endforeach()
include("../../board/project.cmake")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(esp32-s3-touch-amoled-1-8-brookesia-original)

include("${CMAKE_CURRENT_LIST_DIR}/../compiler.cmake")
