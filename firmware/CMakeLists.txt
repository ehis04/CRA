cmake_minimum_required(VERSION 3.20)

set(PICO_BOARD pico2_w CACHE STRING "Board type")
set(PICO_MBEDTLS_CONFIG_FILE "${CMAKE_CURRENT_LIST_DIR}/config/mbedtls_config.h" CACHE FILEPATH "Mbed TLS config")

include(pico_sdk_import.cmake)

project(shiftnote C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

set(SHIFTNOTE_VERSION "0.1.0")
execute_process(
    COMMAND git rev-parse --short=12 HEAD
    WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
    OUTPUT_VARIABLE SHIFTNOTE_BUILD_ID
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET
)
if(NOT SHIFTNOTE_BUILD_ID)
    set(SHIFTNOTE_BUILD_ID "unknown")
endif()

add_executable(shiftnote
    src/main.c
    src/shiftnote_log.c
    src/shiftnote_msg.c
    src/shiftnote_mqtt.c
)

target_include_directories(shiftnote PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/include
    ${CMAKE_CURRENT_LIST_DIR}/config
    ${CMAKE_CURRENT_LIST_DIR}/../keys
)

target_compile_definitions(shiftnote PRIVATE
    SHIFTNOTE_VERSION="${SHIFTNOTE_VERSION}"
    SHIFTNOTE_BUILD_ID="${SHIFTNOTE_BUILD_ID}"
)

target_link_libraries(shiftnote
    pico_stdlib
    pico_cyw43_arch_lwip_threadsafe_background
    pico_lwip_mqtt
    pico_lwip_mbedtls
    pico_mbedtls
    hardware_watchdog
)

pico_enable_stdio_usb(shiftnote 1)
pico_enable_stdio_uart(shiftnote 0)

pico_add_extra_outputs(shiftnote)
