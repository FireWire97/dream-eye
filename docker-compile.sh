#!/bin/bash

# Ensure we're in the script's directory
cd "$(dirname "$0")"

# Remove old binary if it exists
rm -f hello

# Build the Docker image and compile
docker-compose build && docker-compose up --remove-orphans

# Check if compilation was successful
if [ -f hello ]; then
    echo "Compilation successful!"
    echo "Binary information:"
    file hello
    readelf -A hello
else
    echo "Compilation failed!"
    exit 1
fi