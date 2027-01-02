cmake_minimum_required(VERSION 3.20)
project(edgelink_firmware LANGUAGES C CXX ASM)

set(CMAKE_TOOLCHAIN_FILE "${CMAKE_SOURCE_DIR}/cmake/arm-none-eabi.cmake" CACHE PATH "Toolchain file")

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/App/include
    ${CMAKE_SOURCE_DIR}/Drivers/i2c
    ${CMAKE_SOURCE_DIR}/Drivers/bmp180
    ${CMAKE_SOURCE_DIR}/Platform/stm32_hal/Inc
    ${CMAKE_SOURCE_DIR}/Platform/stm32_hal/Inc/cmsis
    ${CMAKE_SOURCE_DIR}/Platform/stm32_hal/Inc/stm32f4xx
)

# Source files
set(APP_SOURCES
    ${CMAKE_SOURCE_DIR}/App/src/main.c
    ${CMAKE_SOURCE_DIR}/App/src/board.c
    ${CMAKE_SOURCE_DIR}/App/src/uart_log.c
    ${CMAKE_SOURCE_DIR}/App/src/device_state.c
    ${CMAKE_SOURCE_DIR}/App/src/telemetry_queue.c
    ${CMAKE_SOURCE_DIR}/App/src/firmware_core.c
    ${CMAKE_SOURCE_DIR}/Drivers/i2c/i2c.c
    ${CMAKE_SOURCE_DIR}/Drivers/bmp180/bmp180.c
)

# Startup + system
set(STARTUP_SRC ${CMAKE_SOURCE_DIR}/Core/Startup/startup_stm32f446xx.s)
set(SYSTEM_SRC ${CMAKE_SOURCE_DIR}/Core/Src/system_stm32f4xx.c)

add_executable(${PROJECT_NAME}
    ${STARTUP_SRC}
    ${SYSTEM_SRC}
    ${APP_SOURCES}
)
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic -Werror -fanalyzer)

# Linker script
set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/STM32F446RETX_FLASH.ld)
target_link_options(${PROJECT_NAME} PRIVATE
    "-T${LINKER_SCRIPT}"
    "-Wl,-Map=${CMAKE_BINARY_DIR}/${PROJECT_NAME}.map"
)

# Compile definitions
target_compile_definitions(${PROJECT_NAME} PRIVATE
    STM32F446xx
    HSE_VALUE=8000000
)

# Post-build: generate .hex, .bin, size report
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${PROJECT_NAME}> ${HEX_OUTPUT}
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}> ${BIN_OUTPUT}
    COMMAND ${CMAKE_SIZE} --format=berkeley $<TARGET_FILE:${PROJECT_NAME}>
    COMMENT "Generating .hex, .bin and size report"
)
