cmake_minimum_required(VERSION 3.16)

project(Sentinel VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(sentinel 
    src/main.cpp
    src/MemoryMonitor.cpp
    src/CpuMonitor.cpp
)

target_include_directories(sentinel PRIVATE include)