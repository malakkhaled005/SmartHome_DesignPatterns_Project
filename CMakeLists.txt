# Minimum CMake version required
cmake_minimum_required(VERSION 3.10)

# Project name and version
project(SmartHomeAutomation VERSION 1.0)

# Specify C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add compile options
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/inc)

# Collect all source files
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Create executable
add_executable(smart_home ${SOURCES})

# Custom targets for building and running
add_custom_target(build
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR}
    COMMENT "Building the project..."
)

add_custom_target(run
    COMMAND smart_home
    DEPENDS smart_home
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Running the application..."
)

# Install target (optional)
install(TARGETS smart_home DESTINATION bin)

# Print build information
message(STATUS "C++ Compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")