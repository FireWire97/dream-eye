#!/bin/bash

# Ensure we're in the script's directory
cd "$(dirname "$0")"

# Create build directory if it doesn't exist
# mkdir -p build

# Clean build directory but preserve the directory itself
# rm -rf build/*

# Build the Docker image and compile
docker-compose build && docker-compose up --remove-orphans

# Check if compilation was successful
if [ -f "build/dream-eye" ]; then
    echo "Build successful!"
    echo
    echo "Binary information:"
    file build/dream-eye
    readelf -A build/dream-eye
    echo
    echo "OpenCV dependencies:"
    ldd build/dream-eye | grep opencv
else
    echo "Build failed! Check the compilation output above for errors."
    exit 1
fi