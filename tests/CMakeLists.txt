include(GoogleTest)
find_package(GTest REQUIRED)
add_executable(graph_test test.cpp)
target_link_libraries(graph_test 
  PUBLIC
  graphic_fun_lib
  PRIVATE 
  GTest::gtest_main)
gtest_discover_tests(graph_test)
