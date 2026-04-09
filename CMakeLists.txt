cmake_minimum_required(VERSION 3.5)
project(GridBot)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

foreach(CONFIG ${CMAKE_CONFIGURATION_TYPES})
    string(TOUPPER ${CONFIG} CONFIG_UPPER)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG_UPPER} ${CMAKE_BINARY_DIR})
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${CONFIG_UPPER} ${CMAKE_BINARY_DIR})
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${CONFIG_UPPER} ${CMAKE_BINARY_DIR})
endforeach()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add subdirectories
add_subdirectory(utilities)
add_subdirectory(params)
add_subdirectory(visualiser)
add_subdirectory(algorithm)
add_subdirectory(simulator)
add_subdirectory(gridbot)

find_package(glfw3 CONFIG REQUIRED)


find_package(yaml-cpp REQUIRED)

# Create executable
add_executable(run run_gridbot.cpp)


# Link libraries
target_link_libraries(run PUBLIC 
    gridbot
    glfw
)

# Compiler warnings (cross-platform)
if(MSVC)
    target_compile_options(run PRIVATE /W4)
else()
    target_compile_options(run PRIVATE -Wall -Wextra)
endif()

# Copy config files after build
add_custom_command(TARGET run POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/config
    $<TARGET_FILE_DIR:run>/config
)