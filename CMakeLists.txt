cmake_minimum_required(VERSION 3.20)

# Enable both C and C++
project(PhysicsSim LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# MinGW compilers (optional if VS Code is already passing them)
set(CMAKE_C_COMPILER "C:\\msys64\\ucrt64\\bin\\gcc.exe")
set(CMAKE_CXX_COMPILER "C:\\msys64\\ucrt64\\bin\\g++.exe")

# Add MSYS2 bin to PATH for cc1 and other tools
set(ENV{PATH} "C:\\msys64\\ucrt64\\bin;C:\\msys64\\usr\\bin;$ENV{PATH}")

# Let CMake find MSYS2's GLFW
list(APPEND CMAKE_PREFIX_PATH "C:/msys64/ucrt64")

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

# GLAD C library
add_library(glad STATIC
    third_party/glad/src/glad.c
)

target_include_directories(glad PUBLIC
    third_party/glad/include
)

# Your executable
add_executable(physics_sim
    src/main.cpp
)

target_include_directories(physics_sim PRIVATE
    third_party/glad/include
    third_party/glm
    src
)
target_link_libraries(physics_sim PRIVATE
    glad           # our GLAD library
    glfw           # from glfw3
    OpenGL::GL     # from OpenGL
)
