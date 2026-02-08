cmake_minimum_required(VERSION 3.25)

add_library(graphic_fun_lib  code/dataGenerators.cpp)
target_include_directories(graphic_fun_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(graphic_fun_lib PUBLIC
    SFML::System
    SFML::Window
    # SFML::Network
    # SFML::Audio
    SFML::Graphics
  )
add_executable(graphic_fun main.cpp)
target_link_libraries(graphic_fun 
  PRIVATE 
    graphic_fun_lib
)
