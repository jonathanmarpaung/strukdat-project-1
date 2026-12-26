cmake_minimum_required(VERSION 3.16)
project(strukdat VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(strukdat
    src/user.cpp
    src/song.cpp
    src/genre.cpp
    src/player.cpp
    src/stack.cpp
    src/queue.cpp
    src/exception.cpp
    src/utils.cpp
    src/menu.cpp
    src/app.cpp
    src/main.cpp
)

target_include_directories(strukdat PRIVATE include)