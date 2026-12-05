cmake_minimum_required(VERSION 3.16)
project(AdventOfCode2026 CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_compile_options(-Wall -Wextra -Wshadow)
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  add_compile_options(-fsanitize=address,undefined -g)
  add_link_options(-fsanitize=address,undefined)
endif()

# Every days/dayXX/solution.cpp becomes an executable named dayXX.
file(GLOB DAY_DIRS RELATIVE ${CMAKE_SOURCE_DIR}/days ${CMAKE_SOURCE_DIR}/days/day*)
foreach(DAY ${DAY_DIRS})
  if(EXISTS ${CMAKE_SOURCE_DIR}/days/${DAY}/solution.cpp)
    add_executable(${DAY} days/${DAY}/solution.cpp)
    target_include_directories(${DAY} PRIVATE ${CMAKE_SOURCE_DIR}/common)
  endif()
endforeach()
