cmake_minimum_required(VERSION 3.20)
project(echo-app)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(DEMO_INSTALL_BIN "" CACHE STRING "Location to install app/script executables")

# C++ configuration
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Boost REQUIRED COMPONENTS system)

# Build options
option(BUILD_CLIENT "Build TCP client" ON)
option(BUILD_SERVER "Build TCP server" ON)

option(DEMO_BUILD_TESTS  "Enable gtests" OFF)

#-------------------------------------------------------
#  Testing
#-------------------------------------------------------

if(DEMO_BUILD_TESTS)
	# this has to be done *before* we include any
	# cmake files that might define tests.
	add_subdirectory(tools/googletest)

	include(CTest)
	include(GoogleTest)
	enable_testing()
    # Custom target to execute all registered tests using CTest with verbose output
	add_custom_target(run_tests COMMAND ${CMAKE_CTEST_COMMAND} -V)

    add_subdirectory(tests)
endif()

# Common configuration
include(cmake/CommonConfig.cmake)

# Independent processes
if(BUILD_CLIENT)
    add_subdirectory(client)
endif()

if(BUILD_SERVER)
    add_subdirectory(server)
endif()
