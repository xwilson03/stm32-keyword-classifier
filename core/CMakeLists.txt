add_executable(main
    environ.cpp
    handlers.cpp
    runtime.cpp
)
target_link_libraries(main cmsis_f411)

set(LINKER_SCRIPT ${PROJECT_SOURCE_DIR}/linker/stm32f411.ld)

target_link_options(main PRIVATE -T ${LINKER_SCRIPT})
set_target_properties(main PROPERTIES LINK_DEPENDS ${LINKER_SCRIPT})
