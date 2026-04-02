#!/bin/bash
# CI/CD & Local Deployment Script

set -e # Exit immediately if a command exits with a non-zero status

BUILD_DIR="build"
TARGET_ELF="AgriNode.elf"

echo "=== Starting Firmware Build Process ==="

# Clean previous build if requested
if [ "$1" == "--clean" ]; then
    echo "[*] Cleaning build directory..."
    rm -rf $BUILD_DIR
fi

# Create build directory
mkdir -p $BUILD_DIR
cd $BUILD_DIR

# Run CMake and Ninja
echo "[*] Generating build files with CMake..."
cmake -G Ninja -DCMAKE_TOOLCHAIN_FILE=../arm-gcc-toolchain.cmake ..

echo "[*] Compiling firmware..."
ninja

echo "[*] Build successful! Size information:"
arm-none-eabi-size $TARGET_ELF

# Flash target using OpenOCD
if [ "$2" == "--flash" ]; then
    echo "[*] Flashing target via ST-Link..."
    openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program $TARGET_ELF verify reset exit"
    echo "[*] Flash complete!"
fi

echo "=== Process Finished ==="
