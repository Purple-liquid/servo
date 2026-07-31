cmake_minimum_required(VERSION 3.13)

include(/home/griffith/pico-sdk/external/pico_sdk_import.cmake)

project(uart_schrittmotor C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(servo
    main.c
    fn.c
)

target_link_libraries(servo
    pico_stdlib
    hardware_pwm
    hardware_gpio
)

pico_add_extra_outputs(servo)