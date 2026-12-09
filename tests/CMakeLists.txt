cmake_minimum_required(VERSION 3.20.0)

list(APPEND BOARD_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(fccu_unit_tests)

target_include_directories(app PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../src
        ${CMAKE_CURRENT_SOURCE_DIR}/../src/core
        ${CMAKE_CURRENT_SOURCE_DIR}/../src/bsp
        ${CMAKE_CURRENT_SOURCE_DIR}/../src/comm
        ${CMAKE_CURRENT_SOURCE_DIR}/../../lib-can-definitions
)

target_sources(app PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../src/core/fccu_controller.c
        ${CMAKE_CURRENT_SOURCE_DIR}/../src/core/fccu_state.c
        ${CMAKE_CURRENT_SOURCE_DIR}/../src/core/fccu_valves.c
        ${CMAKE_CURRENT_SOURCE_DIR}/../src/core/fccu_fan.c
        ${CMAKE_CURRENT_SOURCE_DIR}/../src/core/fccu_flow.c
        ${CMAKE_CURRENT_SOURCE_DIR}/../src/comm/fccu_can.c
        src/test_fccu_state.c
        src/test_fccu_valves.c
        src/test_fccu_fan.c
        src/test_fccu_flow.c
        src/test_fccu_scaling.c
        src/test_fccu_events.c
        src/test_fccu_control_loop.c
        src/test_fccu_can.c
)

# Rygorystyczna kontrola jakości kodu testów i testowanych modułów
target_compile_options(app PRIVATE -Wall -Wextra -Werror)