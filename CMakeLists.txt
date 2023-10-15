cmake_minimum_required(VERSION 3.20)
project(interval_map LANGUAGES CXX)

add_library(interval_map INTERFACE)
target_include_directories(interval_map INTERFACE TestTask/TestTask)
target_compile_features(interval_map INTERFACE cxx_std_17)

include(CTest)
if(BUILD_TESTING)
    find_package(GTest REQUIRED)
    add_executable(interval_map_tests TestTask/TestTask/Test.cpp)
    target_link_libraries(interval_map_tests PRIVATE interval_map GTest::gtest)
    add_test(NAME interval_map COMMAND interval_map_tests)
endif()
