# Hướng dẫn Build và Deploy RTOS Applications

## 1. ESP32 FreeRTOS Version

### Yêu cầu hệ thống:
- ESP-IDF framework (v4.4 hoặc mới hơn)
- Python 3.6+
- CMake 3.16+
- ESP32 development board

### Cài đặt ESP-IDF:
```bash
# Clone ESP-IDF
git clone --recursive https://github.com/espressif/esp-idf.git
cd esp-idf
git checkout v4.4.3

# Cài đặt tools
./install.sh
source ./export.sh
```

### Build và Flash:
```bash
cd rtos_version/esp32_freertos

# Configure project
idf.py menuconfig

# Build
idf.py build

# Flash to ESP32
idf.py -p /dev/ttyUSB0 flash monitor
```

### Tính năng RTOS:
- **Multi-tasking**: 3 tasks chính (main, ui, display)
- **Real-time scheduling**: FreeRTOS scheduler
- **Inter-task communication**: Queues và semaphores
- **Memory management**: Tối ưu cho vi điều khiển
- **Hardware abstraction**: SPI, GPIO, WiFi support

## 2. Embedded Linux RT Version

### Yêu cầu hệ thống:
- Linux với RT kernel (PREEMPT_RT patch)
- GCC với C++17 support
- GTK3 development libraries
- pthread library

### Cài đặt dependencies (Ubuntu/Debian):
```bash
sudo apt update
sudo apt install build-essential cmake pkg-config
sudo apt install libgtk-3-dev libpthread-stubs0-dev
sudo apt install linux-image-rt-amd64  # RT kernel
```

### Build:
```bash
cd rtos_version/embedded_linux_rt
mkdir build && cd build
cmake ..
make -j$(nproc)
```

### Chạy với real-time priority:
```bash
sudo ./untitled1_embedded_rt
```

### Tính năng RT:
- **Real-time scheduling**: SCHED_FIFO policy
- **Memory locking**: mlockall() để tránh paging
- **Priority-based tasks**: 4 mức độ ưu tiên
- **Low latency**: Tối ưu cho ứng dụng thời gian thực
- **System monitoring**: Theo dõi tài nguyên hệ thống

## 3. So sánh các phiên bản:

| Tính năng | Qt GUI | ESP32 FreeRTOS | Linux RT |
|-----------|---------|----------------|----------|
| GUI Framework | Qt Widgets | Custom Display | GTK3 |
| Real-time | Không | Hard RT | Soft RT |
| Memory Usage | Cao | Thấp | Trung bình |
| Hardware Support | Desktop | Embedded MCU | Embedded SBC |
| Development Complexity | Thấp | Cao | Trung bình |
| Determinism | Thấp | Cao | Trung bình |

## 4. Tùy chỉnh cho ứng dụng cụ thể:

### Cho ESP32:
- Sửa `main/Kconfig.projbuild` để thêm cấu hình
- Thay đổi `display_manager.cpp` cho display cụ thể
- Thêm sensor drivers trong `main/` folder
- Cấu hình WiFi trong `menuconfig`

### Cho Linux RT:
- Thay đổi `main_window_rt.cpp` cho GUI khác
- Sửa `sensor_interface.cpp` cho hardware cụ thể
- Điều chỉnh task priorities trong `rt_task_manager.cpp`
- Thêm network support nếu cần

## 5. Debug và Monitoring:

### ESP32:
```bash
idf.py monitor  # Serial monitor
idf.py gdb      # GDB debugging
```

### Linux RT:
```bash
# Kiểm tra real-time capabilities
cat /sys/kernel/realtime

# Monitor task scheduling
trace-cmd record -e sched ./untitled1_embedded_rt
trace-cmd report

# Check latency
cyclictest -p 80 -n -i 10000 -l 10000
```

## 6. Deployment:

### ESP32:
- Flash binary lên chip qua UART/USB
- OTA updates qua WiFi
- Production với encrypted flash

### Linux RT:
- Cross-compile cho target architecture
- Package với systemd service
- Deploy qua SSH/SCP hoặc package manager

Chọn phiên bản phù hợp dựa trên yêu cầu real-time, hardware constraints và complexity của ứng dụng.