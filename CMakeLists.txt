cmake_minimum_required(VERSION 3.25)
project(graphicFun VERSION 0.1 LANGUAGES CXX)
include(CTest)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML REQUIRED)
add_subdirectory(src)

if(BUILD_TESTING)
  add_subdirectory(tests)
endif()