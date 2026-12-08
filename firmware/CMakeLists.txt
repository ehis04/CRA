cmake_minimum_required(VERSION 3.20)

set(PICO_BOARD pico2_w CACHE STRING "Board type")

include(pico_sdk_import.cmake)

project(shiftnote C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(shiftnote
    src/main.c
)

target_include_directories(shiftnote PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/include
    ${CMAKE_CURRENT_LIST_DIR}/config
)

target_link_libraries(shiftnote
    pico_stdlib
    pico_cyw43_arch_none
)

pico_enable_stdio_usb(shiftnote 1)
pico_enable_stdio_uart(shiftnote 0)

pico_add_extra_outputs(shiftnote)
