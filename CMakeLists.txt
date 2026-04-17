cmake_minimum_required(VERSION 3.13)

project(uart_project C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(uart_project
    uart_driver.c
)

target_include_directories(uart_project PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)