cmake_minimum_required(VERSION 3.10...3.27)
project(gridbot)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall")

set(GLFW_ROOT "D:/Github/glfw")
# include_directories(${GLFW_ROOT}/include)  # GLFW headers
set(GLAD_ROOT "D:/Github/GridBot/glad")

# Add glad source file
# add_library(glad STATIC ${GLAD_ROOT}/src/glad.c)
# target_include_directories(glad PUBLIC ${GLAD_ROOT}/include)

add_library(${PROJECT_NAME} STATIC src/gridbot.cpp)
target_include_directories(${PROJECT_NAME} PUBLIC include ${GLAD_ROOT}/include ${GLFW_ROOT}/include)
target_link_libraries(${PROJECT_NAME} PUBLIC algorithm simulator utilities parameters visualiser)