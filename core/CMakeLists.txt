add_executable(xplayer 
  src/genre.cpp
  src/user.cpp
  src/song.cpp
  src/queue.cpp
  src/main.cpp
)

target_include_directories(xplayer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(xplayer PRIVATE terminal)
set_target_properties(xplayer PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")