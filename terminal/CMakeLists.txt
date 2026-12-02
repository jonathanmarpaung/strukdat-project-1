add_library(terminal STATIC 
  src/test.cpp
)

target_include_directories(terminal PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)