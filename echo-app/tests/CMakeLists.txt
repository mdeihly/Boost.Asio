set(TEST_SRC source/hello_test.cc)

add_executable(hello_test
    ${TEST_SRC}
)

target_link_libraries(hello_test gtest_main)

gtest_add_tests(TARGET hello_test SOURCES ${TEST_SRC})

add_dependencies(run_tests hello_test)

install(TARGETS hello_test
RUNTIME DESTINATION "${DEMO_INSTALL_BIN}"
)
