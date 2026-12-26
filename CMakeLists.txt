cmake_minimum_required(VERSION 3.16)
project(TicTacToe LANGUAGES CXX)

# Use modern C++
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Treat the project root as source dir
set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)
set(INC_DIR ${CMAKE_SOURCE_DIR}/header)

# Collect sources
file(GLOB_RECURSE SOURCE_FILES
    "${SRC_DIR}/*.cpp"
)

# Create executable
add_executable(TicTacToe 
              ${CMAKE_SOURCE_DIR}/main.cpp
              ${SOURCE_FILES}
)

# Include headers
target_include_directories(TicTacToe PRIVATE ${INC_DIR})

# Place binary in build/bin
set_target_properties(TicTacToe PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Default build type
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# MSYS/MinGW-specific: ensure .exe suffix on Windows
if(WIN32)
  set_target_properties(TicTacToe PROPERTIES OUTPUT_NAME "TicTacToe")
endif()
