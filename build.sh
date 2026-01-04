#!/bin/bash

# Build script for Rust Playground C++

set -e

echo "=== Rust Playground C++ Build Script ==="

# Check if external/imgui exists
if [ ! -d "external/imgui" ]; then
    echo "ImGui not found. Cloning from GitHub..."
    mkdir -p external
    cd external
    git clone --depth 1 https://github.com/ocornut/imgui.git
    cd ..
fi

# Create build directory
mkdir -p build
cd build

# Run CMake
echo "Running CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build
echo "Building..."
cmake --build . --config Release -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

echo ""
echo "=== Build Complete ==="
echo "Executable: build/RustPlaygroundCpp"
echo ""
echo "To run:"
echo "  ./build/RustPlaygroundCpp"
