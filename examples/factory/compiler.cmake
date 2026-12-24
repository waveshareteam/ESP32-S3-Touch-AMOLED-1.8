# mcp-c-sdk 2.0.1 triggers GCC 14's conservative bounded-strncpy warning.
# Keep the managed component unchanged and relax only that warning on its own
# target.
if(TARGET __idf_espressif__mcp-c-sdk AND CMAKE_C_COMPILER_ID STREQUAL "GNU")
    target_compile_options(__idf_espressif__mcp-c-sdk PRIVATE
        -Wno-error=stringop-truncation
    )
endif()

# ESP Boost 0.3.1 uses pre-C++26 varargs declarations in Graphviz.
if(TARGET __idf_espressif__esp-boost AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(__idf_espressif__esp-boost PRIVATE
        "$<$<COMPILE_LANGUAGE:CXX>:-Wno-error=deprecated-variadic-comma-omission>")
endif()
