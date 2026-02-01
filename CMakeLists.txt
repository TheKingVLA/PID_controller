cmake_minimum_required(VERSION 3.20)
project(PID_controller LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Python3 REQUIRED COMPONENTS Development NumPy)

add_executable(output
  src/PID.cpp
  tests/PID_test
)

set_source_files_properties(tests/PID_test PROPERTIES LANGUAGE CXX)

target_include_directories(output PRIVATE
  ${CMAKE_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/include
  ${Python3_INCLUDE_DIRS}
  ${Python3_NumPy_INCLUDE_DIRS}
)

target_link_libraries(output PRIVATE Python3::Python)
