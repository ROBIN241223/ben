#!/bin/bash

# Build script cho STM32H753 RTOS Application
echo "======================================"
echo "STM32H753 RTOS Application Build Tool"
echo "======================================"

# Kiểm tra toolchain
echo "Checking ARM GCC toolchain..."
if ! command -v arm-none-eabi-gcc &> /dev/null; then
    echo "❌ ARM GCC toolchain không tìm thấy!"
    echo "Cài đặt toolchain:"
    echo "sudo apt update"
    echo "sudo apt install gcc-arm-none-eabi binutils-arm-none-eabi"
    exit 1
fi

echo "✅ ARM GCC toolchain OK"
arm-none-eabi-gcc --version | head -1

# Tạo thư mục build
echo ""
echo "Creating build directory..."
if [ -d "build" ]; then
    echo "Cleaning old build..."
    rm -rf build
fi

mkdir build
cd build

# Configure với CMake
echo ""
echo "Configuring with CMake..."
cmake .. -DCMAKE_TOOLCHAIN_FILE=../arm-none-eabi-gcc.cmake -DCMAKE_BUILD_TYPE=Debug

if [ $? -ne 0 ]; then
    echo "❌ CMake configuration thất bại!"
    exit 1
fi

echo "✅ CMake configuration thành công"

# Build project
echo ""
echo "Building project..."
make -j$(nproc)

if [ $? -ne 0 ]; then
    echo "❌ Build thất bại!"
    exit 1
fi

echo "✅ Build thành công!"

# Hiển thị thông tin file
echo ""
echo "Build results:"
ls -la *.elf *.bin *.hex 2>/dev/null || echo "No output files found"

# Hiển thị memory usage
if [ -f "untitled1_stm32h753.elf" ]; then
    echo ""
    echo "Memory usage:"
    arm-none-eabi-size untitled1_stm32h753.elf
fi

echo ""
echo "======================================"
echo "Build hoàn thành!"
echo "Để flash lên board:"
echo "st-flash write untitled1_stm32h753.bin 0x8000000"
echo "======================================"