set(CMAKE_C_COMPILER   arm-none-eabi-gcc)
set(CMAKE_CXX_COMPILER arm-none-eabi-g++)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

cmake_minimum_required(VERSION 3.24)
project(stm32_keyword_classifier)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(
    -Wall
    -Werror=attributes
    -fno-exceptions
    -fno-rtti
    -ffreestanding
    -ffunction-sections
    -fdata-sections

    -mcpu=cortex-m4
    -mthumb
)

add_link_options(
    -nostartfiles
    -Wl,--gc-sections
    -mcpu=cortex-m4
    -mthumb
)

add_subdirectory(subs)
add_subdirectory(core)
