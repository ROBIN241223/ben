# ESP32 FreeRTOS Version
cmake_minimum_required(VERSION 3.16)

# Set the project name
set(PROJECT_NAME "untitled1_rtos")

# Include ESP-IDF build system
include($ENV{IDF_PATH}/tools/cmake/project.cmake)

# Define the project
project(${PROJECT_NAME})

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add compile definitions for RTOS
add_compile_definitions(
    RTOS_BUILD=1
    ESP32_PLATFORM=1
)