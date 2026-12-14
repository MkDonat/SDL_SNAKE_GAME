cmake_minimum_required(VERSION 3.16)

project(
  SNAKE
  VERSION 0.0.1
  DESCRIPTION "A classic snake game."
  LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Executable
set(exec "snake")

# LIBs
set(libcommun "LIB_COMMUN")
set(libappstate "LIB_APPSTATE")

set(
  PROJECT_INCLUDE_DIR
  "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# Rechercher SDL3 installe sur le systeme
find_package(SDL3 REQUIRED CONFIG)

add_subdirectory(src)

# Link LIBs to executable
target_link_libraries(
  ${exec} PRIVATE
  #${libcommun} 
  ${libappstate}
  SDL3::SDL3
)
