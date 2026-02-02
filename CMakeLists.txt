# SPDX-License-Identifier: GPL-3.0-or-later

cmake_minimum_required(VERSION 3.15)
project(kd87a_driver C)

include(cmake/options.cmake)

set(CMAKE_C_STANDARD 99)

add_library(kd87a SHARED src/driver.c src/transport/std/std.c)

target_include_directories(kd87a PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

if (DRIVER_ENABLE_EXAMPLES)
    add_subdirectory(examples)
endif()
