# Embedded Linux RT Version
cmake_minimum_required(VERSION 3.16)

project(untitled1_embedded_rt VERSION 1.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add compile definitions for RT Linux
add_compile_definitions(
    RT_LINUX_BUILD=1
    _GNU_SOURCE=1
)

# Find required packages
find_package(PkgConfig REQUIRED)
find_package(Threads REQUIRED)

# Find GTK3 for simple GUI (alternative to Qt for embedded)
pkg_check_modules(GTK3 REQUIRED gtk+-3.0)

# Include directories
include_directories(${GTK3_INCLUDE_DIRS})

# Set compiler flags for real-time
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2 -Wall -Wextra")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -D_REENTRANT -pthread")

# Add executable
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/main_window_rt.cpp
    src/rt_task_manager.cpp
    src/sensor_interface.cpp
    src/display_interface.cpp
    src/system_monitor.cpp
)

# Link libraries
target_link_libraries(${PROJECT_NAME} 
    ${GTK3_LIBRARIES}
    ${CMAKE_THREAD_LIBS_INIT}
    rt  # Real-time library
)

# Set linker flags
target_link_directories(${PROJECT_NAME} PRIVATE ${GTK3_LIBRARY_DIRS})
target_compile_options(${PROJECT_NAME} PRIVATE ${GTK3_CFLAGS_OTHER})

# Install target
install(TARGETS ${PROJECT_NAME} DESTINATION bin)