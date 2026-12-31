add_executable(main
    environ.cpp
    handlers.cpp
    runtime.cpp
)

set(LINKER_SCRIPT ${PROJECT_SOURCE_DIR}/linker/stm32f411.ld)

target_link_options(main PRIVATE -T ${LINKER_SCRIPT})
set_target_properties(main PROPERTIES LINK_DEPENDS ${LINKER_SCRIPT})
