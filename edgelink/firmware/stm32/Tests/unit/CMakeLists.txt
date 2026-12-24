cmake_minimum_required(VERSION 3.20)
project(edgelink_firmware_tests C)

add_executable(test_firmware
    test_bmp180.c
    ${CMAKE_CURRENT_LIST_DIR}/../../Drivers/bmp180/bmp180.c
)
target_include_directories(test_firmware PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/../../Drivers/bmp180
    ${CMAKE_CURRENT_LIST_DIR}/../../Drivers/i2c
)
target_compile_options(test_firmware PRIVATE -Wall -Wextra -Werror)
