add_library(cmsis_f411 INTERFACE)
target_include_directories(cmsis_f411 SYSTEM INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/cmsis-core/CMSIS/Core/Include
    ${CMAKE_CURRENT_SOURCE_DIR}/cmsis-device-f4/Include
)
target_compile_definitions(cmsis_f411 INTERFACE STM32F411xE)
