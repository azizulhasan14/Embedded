# Toolchain for STM32F446RE (Cortex-M4F)
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_CXX_COMPILER arm-none-eabi-g++)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)
set(CMAKE_OBJCOPY arm-none-eabi-objcopy)
set(CMAKE_SIZE arm-none-eabi-size)

# Cortex-M4F flags (STM32F446RE)
set(COMMON_FLAGS "-mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16")
set(CMAKE_C_FLAGS "${COMMON_FLAGS} -std=gnu11 -Wall -Wextra -Wpedantic -ffunction-sections -fdata-sections")
set(CMAKE_CXX_FLAGS "${COMMON_FLAGS} -std=gnu++17 -Wall -Wextra -Wpedantic -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti")
set(CMAKE_ASM_FLAGS "${COMMON_FLAGS}")
set(CMAKE_EXE_LINKER_FLAGS "-Wl,--gc-sections -specs=nano.specs -specs=nosys.specs")

# Build types
set(CMAKE_C_FLAGS_DEBUG "-g3 -O0")
set(CMAKE_C_FLAGS_RELEASE "-O2 -DNDEBUG")

# Output formats (used by CMakeLists.txt after target creation)
set(HEX_OUTPUT "${CMAKE_BINARY_DIR}/${PROJECT_NAME}.hex")
set(BIN_OUTPUT "${CMAKE_BINARY_DIR}/${PROJECT_NAME}.bin")