cmake_minimum_required(VERSION 3.20)

project(tubes VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(tubes 
  src/genre.cpp
  src/song.cpp
  src/queue.cpp
  src/song.cpp
  src/main.cpp
  src/user.cpp
  src/menu.cpp
)

target_include_directories(tubes PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)