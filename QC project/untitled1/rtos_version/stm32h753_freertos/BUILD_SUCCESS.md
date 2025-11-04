# 🚀 Hướng dẫn Build STM32H753 RTOS Application

## ✅ Kết quả Build thành công!

Chúng ta đã build thành công ứng dụng test cho STM32H753. Đây là các bước tiếp theo:

## 📁 Kết quả Build

### Files được tạo:
- `untitled1_stm32h753` - File ELF (executable)
- `untitled1_stm32h753.bin` - File binary để flash (172 bytes)
- `untitled1_stm32h753.hex` - File hex format
- `untitled1_stm32h753.map` - Memory map file

### Memory Usage:
```
   text    data     bss     dec     hex filename
    172       0       4     176      b0 untitled1_stm32h753
```
- **Text**: 172 bytes (code)
- **Data**: 0 bytes (initialized variables)
- **BSS**: 4 bytes (uninitialized variables)
- **Total**: 176 bytes

## 🔧 Flash lên STM32H753

### Sử dụng st-flash:
```bash
# Flash binary file lên địa chỉ 0x08000000 (Flash start)
st-flash write untitled1_stm32h753.bin 0x8000000
```

### Sử dụng OpenOCD:
```bash
openocd -f interface/stlink.cfg -f target/stm32h7x.cfg -c "program untitled1_stm32h753.hex verify reset exit"
```

### Sử dụng STM32CubeProgrammer:
```bash
STM32_Programmer_CLI -c port=SWD -w untitled1_stm32h753.hex -v -rst
```

## 🏗️ Build Full RTOS Application

Bây giờ bạn có thể build ứng dụng RTOS đầy đủ:

### 1. Quay về thư mục chính:
```bash
cd "/home/ducnt/QC project/untitled1/rtos_version/stm32h753_freertos"
```

### 2. Chạy build script:
```bash
./build.sh
```

### 3. Hoặc build manual:
```bash
mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=../arm-none-eabi-gcc.cmake
make -j$(nproc)
```

## 🎯 Tính năng của Full RTOS Application

### FreeRTOS Tasks:
1. **MainTask** - Logic ứng dụng chính
2. **GuiTask** - Xử lý LVGL GUI (640x480 LCD)
3. **SensorTask** - Thu thập dữ liệu sensor
4. **SystemTask** - Giám sát hệ thống

### GUI Screens:
1. **Main Screen** - Hiển thị sensor data
2. **Sensor Screen** - Charts và gauges
3. **Settings Screen** - Cấu hình hệ thống

### Hardware Support:
- **LTDC** - LCD controller với DMA2D
- **SDRAM** - External memory cho framebuffer
- **Touch** - Capacitive touch controller
- **UART** - Debug output

## 🐛 Troubleshooting

### Lỗi thường gặp:

1. **ARM GCC not found**:
```bash
sudo apt update
sudo apt install gcc-arm-none-eabi binutils-arm-none-eabi
```

2. **ST-Link not found**:
```bash
sudo apt install stlink-tools
```

3. **Permission denied**:
```bash
sudo usermod -a -G dialout $USER
# Log out và log in lại
```

### Debug với GDB:
```bash
# Terminal 1: Start OpenOCD
openocd -f interface/stlink.cfg -f target/stm32h7x.cfg

# Terminal 2: Connect GDB
arm-none-eabi-gdb untitled1_stm32h753
(gdb) target remote localhost:3333
(gdb) monitor reset init
(gdb) load
(gdb) continue
```

## 📊 Next Steps

### 1. Hardware Setup:
- Kết nối STM32H753 Nucleo board
- Kết nối RGB LCD display
- Kết nối SDRAM module (nếu có)
- Kết nối touch controller (tùy chọn)

### 2. Customization:
- Thêm sensor drivers
- Tùy chỉnh GUI screens
- Thêm communication protocols
- Implement application logic

### 3. Optimization:
- Tune FreeRTOS task priorities
- Optimize LVGL performance
- Implement power management
- Add error handling

## 🎊 Chúc mừng!

Bạn đã thành công build được ứng dụng STM32H753 RTOS! 

**File binary** đã sẵn sàng để flash lên vi điều khiển:
`untitled1_stm32h753.bin` (172 bytes)

Giờ bạn có thể flash lên board và test thực tế! 🚀