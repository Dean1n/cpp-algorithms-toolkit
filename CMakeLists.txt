cmake_minimum_required(VERSION 3.14)
project(cpp_algorithms_toolkit LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(toolkit INTERFACE)
target_include_directories(toolkit INTERFACE include)

add_executable(toolkit_demo src/main.cpp)
target_link_libraries(toolkit_demo PRIVATE toolkit)

add_executable(toolkit_tests tests/test.cpp)
target_link_libraries(toolkit_tests PRIVATE toolkit)

enable_testing()
add_test(NAME toolkit_tests COMMAND toolkit_tests)
