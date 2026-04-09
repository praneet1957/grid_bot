cmake_minimum_required(VERSION 3.10...3.27)
project(utilities)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall ")

add_library(${PROJECT_NAME} STATIC src/utilities.cpp)
target_include_directories(${PROJECT_NAME} PUBLIC include)