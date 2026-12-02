cmake_minimum_required(VERSION 3.16)
project(rgb_yuv_conv CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-O3 -march=native)
endif()

include_directories(include)
file(GLOB SRC_FILES src/*.cpp)
add_executable(rgb_yuv_bench ${SRC_FILES})
