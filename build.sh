#!/bin/bash

# Build script for timestamp service
set -e

echo "Building Timestamp Service..."

# Create build directory
mkdir -p build

# Generate protobuf code
echo "Generating protobuf code..."
buf generate

# Build with CMake
echo "Building with CMake..."
cd build
cmake ..
make -j"$(nproc 2>/dev/null || sysctl -n hw.logicalcpu)"

echo "Build completed successfully!"
echo "Run ./build/timestamp_server to start the service"
