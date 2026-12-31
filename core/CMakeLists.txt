add_library(runtime runtime.cpp)

add_library(handlers handlers.cpp)
target_link_libraries(handlers runtime)

add_executable(startup startup.cpp)
target_link_libraries(startup
    runtime
    handlers
)
target_link_options(startup
    PRIVATE
        -T ${CMAKE_SOURCE_DIR}/linker/stm32f411.ld
)
