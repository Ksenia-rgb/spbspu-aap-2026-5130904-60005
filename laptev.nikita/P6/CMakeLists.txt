cmake_minimum_required(VERSION 3.10)
project(practice6 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_executable(practice6
  main.cpp
  rectangle.cpp
  circle.cpp
  diamond.cpp
  shape-utils.cpp
  composite-shape.cpp
  polymorphic-composite-shape.cpp)
