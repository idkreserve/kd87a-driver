# cmake_minimum_required(VERSION 3.15)
# project(kd87a_driver C)

# set(CMAKE_C_STANDARD 11)

# add_library(driver SHARED src/driver.c)
# target_include_directories(driver PRIVATE include)

# add_executable(kd_cli src/main.c)
# target_link_libraries(kd_cli PRIVATE driver)
# target_include_directories(kd_cli PRIVATE include)

cmake_minimum_required(VERSION 3.15)
project(kd87a_driver C)

include(cmake/options.cmake)

set(CMAKE_C_STANDARD 99)

add_library(kd87a SHARED src/driver.c)

target_include_directories(kd87a PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

if (DRIVER_ENABLE_EXAMPLES)
    add_subdirectory(examples)
endif()
