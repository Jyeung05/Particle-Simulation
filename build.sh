#!/bin/bash

# Build script for physics simulation

MSYS_BIN="C:\\msys64\\ucrt64\\bin"
MSYS_LIB="C:\\msys64\\ucrt64\\lib"
MSYS_INC="C:\\msys64\\ucrt64\\include"

# Compile glad.c
echo "Compiling glad.c..."
"${MSYS_BIN}/gcc.exe" -std=c11 -I"third_party/glad/include" -c "third_party/glad/src/glad.c" -o "build/glad.o"

# Compile main.cpp
echo "Compiling main.cpp..."
"${MSYS_BIN}/g++.exe" -std=c++17 -I"third_party/glad/include" -I"src" -I"${MSYS_INC}" -c "src/main.cpp" -o "build/main.o"

# Link with GLFW and OpenGL
echo "Linking..."
"${MSYS_BIN}/g++.exe" -o "build/physics_sim.exe" "build/glad.o" "build/main.o" \
    -L"${MSYS_LIB}" \
    -lglfw3 -lopengl32 -lgdi32

# Copy required DLLs
echo "Copying DLL files..."
cp "${MSYS_BIN}/glfw3.dll" build/ 2>/dev/null || true
cp "${MSYS_BIN}/libstdc++-6.dll" build/ 2>/dev/null || true
cp "${MSYS_BIN}/libgcc_s_seh-1.dll" build/ 2>/dev/null || true
cp "${MSYS_BIN}/libwinpthread-1.dll" build/ 2>/dev/null || true

echo "Build complete!"
ls -lh build/physics_sim.exe
echo ""
echo "DLLs in build directory:"
ls -1 build/*.dll 2>/dev/null || echo "No DLLs found"
