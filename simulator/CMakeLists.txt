cmake_minimum_required(VERSION 3.10...3.27)
project(simulator)

set(CMAKE_CXX_STANDARD 17)
set(CMKAE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(${PROJECT_NAME} STATIC src/simulator.cpp)
target_include_directories(${PROJECT_NAME} PUBLIC include)

set(LIB utilities parameters)
target_link_libraries(${PROJECT_NAME} PUBLIC ${LIB})


