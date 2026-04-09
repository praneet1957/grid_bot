cmake_minimum_required(VERSION 3.10)
project(visualiser LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# -----------------------
# GLAD
# -----------------------
add_library(glad
    ${CMAKE_SOURCE_DIR}/glad/src/glad.c
)

target_include_directories(glad
    PUBLIC
        ${CMAKE_SOURCE_DIR}/glad/include
)

# -----------------------
# GLFW (system-installed)
# -----------------------
find_package(glfw3 CONFIG REQUIRED)

# -----------------------
# Visualiser library
# -----------------------
add_library(visualiser
    src/visualiser.cpp
)

target_include_directories(visualiser
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(visualiser
    PUBLIC
        parameters
        utilities
        glad          # propagates glad headers
    PRIVATE
        glfw
)

