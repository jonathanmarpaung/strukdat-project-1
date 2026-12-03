add_library(database STATIC 
  src/data.cpp
)

target_include_directories(database PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)