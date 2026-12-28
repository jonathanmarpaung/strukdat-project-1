cmake_minimum_required(VERSION 3.16)
project(zova VERSION 1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(zova
    src/user.cpp
    src/song.cpp
    src/menu.cpp
    src/main.cpp
)

target_include_directories(zova PRIVATE include)

if(WIN32 AND (CMAKE_C_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "GNU"))
    target_compile_options(zova PRIVATE
        -finput-charset=UTF-8
        -fexec-charset=UTF-8
    )
endif()