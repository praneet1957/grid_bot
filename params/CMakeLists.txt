cmake_minimum_required(VERSION 3.10...3.27)
project(parameters)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall ")

find_package(yaml-cpp REQUIRED)
add_library(${PROJECT_NAME} STATIC src/parameters.cc)
target_include_directories(${PROJECT_NAME} PUBLIC include)
target_link_libraries(${PROJECT_NAME} PUBLIC yaml-cpp utilities)