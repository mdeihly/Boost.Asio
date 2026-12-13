#!/bin/bash
set -e

# Install dependencies (first time only)
# sudo apt update
# sudo apt install -y build-essential cmake libboost-dev libboost-system-dev

# Clean previous build
rm -rf build bin

# Configure
cmake -S . -B build \
    -DCMAKE_BUILD_TYPE=Release \
    -DDEMO_INSTALL_BIN=bin \
    -DCMAKE_INSTALL_PREFIX="$PWD"

# Build
cmake --build build -j$(nproc)

# Run tests
ctest --test-dir build --output-on-failure

# Install
cmake --install build