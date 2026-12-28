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