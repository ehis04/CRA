cmake_minimum_required(VERSION 3.20)
project(shiftnote_host_tests C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

enable_testing()

add_library(unity STATIC
    unity/unity.c
)
target_include_directories(unity PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}/unity
)

add_executable(test_msg
    test_msg.c
    ${CMAKE_CURRENT_LIST_DIR}/../src/shiftnote_msg.c
)
target_include_directories(test_msg PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/../include
)
target_link_libraries(test_msg PRIVATE unity)
add_test(NAME test_msg COMMAND test_msg)

add_executable(test_ringbuf
    test_ringbuf.c
    ${CMAKE_CURRENT_LIST_DIR}/../src/shiftnote_ringbuf.c
)
target_include_directories(test_ringbuf PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/../include
)
target_link_libraries(test_ringbuf PRIVATE unity)
add_test(NAME test_ringbuf COMMAND test_ringbuf)
