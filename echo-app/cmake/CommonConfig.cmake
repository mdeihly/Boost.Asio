# Common target configuration
function(configure_demo_target TARGET_NAME)

    target_include_directories(${TARGET_NAME} PRIVATE
        ${CMAKE_SOURCE_DIR}/include
    )

    target_link_libraries(${TARGET_NAME} PRIVATE
        Boost::headers
        Boost::system
    )

    # Compiler warnings
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${TARGET_NAME} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wno-reorder
            -Wunused-parameter # disable warnings about unused vars, functions, etc
        )
    endif()

endfunction()
