# STM32H753 FreeRTOS Application Build Guide

## Tổng quan
Dự án này là một ứng dụng RTOS hoàn chỉnh cho vi điều khiển STM32H753, sử dụng FreeRTOS và giao diện đồ họa LVGL.

## Yêu cầu hệ thống

### Hardware Requirements:
- **STM32H753ZI Nucleo board** hoặc tương tự
- **LCD Display RGB interface** (640x480, RGB565)
- **External SDRAM** (cho framebuffer)
- **Touch controller** (tùy chọn)
- **ST-Link debugger**

### Software Requirements:
- **STM32CubeIDE** v1.13.0 hoặc mới hơn
- **ARM GCC Toolchain** 
- **STM32CubeMX** (cho cấu hình)
- **ST-Link utilities**

## Cấu trúc dự án

```
stm32h753_freertos/
├── Core/
│   ├── Inc/           # Header files
│   └── Src/           # Source files chính
├── Drivers/
│   └── STM32H7xx_HAL_Driver/  # HAL drivers
├── Middlewares/
│   └── Third_Party/
│       └── FreeRTOS/  # FreeRTOS source
├── GUI/
│   ├── Inc/           # GUI header files
│   └── Src/           # GUI implementation
└── CMakeLists.txt     # Build configuration
```

## Tính năng chính

### 1. FreeRTOS Tasks:
- **MainTask**: Logic ứng dụng chính
- **GuiTask**: Xử lý giao diện người dùng  
- **SensorTask**: Thu thập dữ liệu sensor
- **SystemTask**: Giám sát hệ thống

### 2. GUI Features (LVGL):
- **Main Screen**: Hiển thị dữ liệu sensor
- **Sensor Screen**: Biểu đồ và đồ thị
- **Settings Screen**: Cấu hình hệ thống
- **Navigation**: Thanh điều hướng

### 3. Hardware Support:
- **LTDC**: Controller LCD với DMA2D acceleration
- **SDRAM**: External memory cho framebuffer
- **UART**: Debug output
- **GPIO**: LED indicators và buttons

## Build và Deploy

### 1. Environment Setup:
```bash
# Install STM32CubeIDE
wget https://www.st.com/content/ccc/resource/technical/software/sw_development_suite/group0/c3/c7/7e/ac/8c/4a/49/43/stm32cubeide_lnx/files/st-stm32cubeide_1.13.0_18220_20230608_1017_amd64.deb.zip

# Install ARM toolchain
sudo apt update
sudo apt install gcc-arm-none-eabi binutils-arm-none-eabi

# Install CMake
sudo apt install cmake ninja-build
```

### 2. Build Process:
```bash
cd stm32h753_freertos

# Create build directory
mkdir build && cd build

# Configure with CMake
cmake .. -DCMAKE_TOOLCHAIN_FILE=../arm-none-eabi-gcc.cmake -G Ninja

# Build project
ninja

# Or using make
make -j$(nproc)
```

### 3. Flash to Target:
```bash
# Using st-link
st-flash write untitled1_stm32h753.bin 0x8000000

# Using OpenOCD
openocd -f interface/stlink.cfg -f target/stm32h7x.cfg -c "program untitled1_stm32h753.hex verify reset exit"

# Using STM32CubeProgrammer
STM32_Programmer_CLI -c port=SWD -w untitled1_stm32h753.hex -v -rst
```

## Configuration

### 1. STM32CubeMX Configuration:

#### System Core:
- **RCC**: HSE 25MHz, PLL to 400MHz
- **SYS**: SysTick timer
- **NVIC**: FreeRTOS interrupts

#### Peripherals:
- **LTDC**: RGB interface, 640x480@60Hz
- **FMC**: SDRAM controller
- **DMA2D**: Graphics acceleration
- **USART3**: Debug output (115200 baud)

#### Middleware:
- **FreeRTOS**: CMSIS_V2, Heap_4
- **LVGL**: v8.3 or higher

### 2. Memory Map:
```
Flash (2MB):    0x08000000 - 0x081FFFFF
RAM (1MB):      0x20000000 - 0x200FFFFF  
SDRAM (8MB):    0xC0000000 - 0xC07FFFFF
Framebuffer:    0xC0000000 (640x480x2 = 614KB)
```

### 3. FreeRTOS Configuration:
```c
#define configUSE_PREEMPTION                     1
#define configUSE_IDLE_HOOK                      0
#define configUSE_TICK_HOOK                      0
#define configCPU_CLOCK_HZ                       400000000
#define configTICK_RATE_HZ                       1000
#define configMAX_PRIORITIES                     56
#define configMINIMAL_STACK_SIZE                 128
#define configTOTAL_HEAP_SIZE                    65536
#define configUSE_TRACE_FACILITY                 1
#define configUSE_16_BIT_TICKS                   0
#define configUSE_MUTEXES                        1
#define configUSE_COUNTING_SEMAPHORES            1
#define configUSE_ALTERNATIVE_API                0
#define configQUEUE_REGISTRY_SIZE                8
#define configUSE_QUEUE_SETS                     1
#define configUSE_TIME_SLICING                   1
#define configUSE_NEWLIB_REENTRANT               0
#define configENABLE_BACKWARD_COMPATIBILITY      0
#define configUSE_TASK_NOTIFICATIONS             1
```

## Debug và Testing

### 1. Serial Debug:
```bash
# Connect to UART3 (ST-Link VCP)
minicom -D /dev/ttyACM0 -b 115200

# Or using screen
screen /dev/ttyACM0 115200
```

### 2. GDB Debugging:
```bash
# Start OpenOCD
openocd -f interface/stlink.cfg -f target/stm32h7x.cfg

# Connect GDB
arm-none-eabi-gdb untitled1_stm32h753.elf
(gdb) target remote localhost:3333
(gdb) monitor reset init
(gdb) load
(gdb) continue
```

### 3. Performance Analysis:
```c
// Task runtime statistics
void vTaskGetRunTimeStats(char *pcWriteBuffer);

// Heap usage monitoring  
size_t xPortGetFreeHeapSize(void);
size_t xPortGetMinimumEverFreeHeapSize(void);

// Stack high water mark
UBaseType_t uxTaskGetStackHighWaterMark(TaskHandle_t xTask);
```

## Customization

### 1. Adding New Screens:
```c
// In gui_main.h
typedef enum {
    GUI_SCREEN_MAIN = 0,
    GUI_SCREEN_SENSOR,
    GUI_SCREEN_SETTINGS,
    GUI_SCREEN_CUSTOM,    // Add new screen
    GUI_SCREEN_COUNT
} gui_screen_t;

// In gui_main.c
lv_obj_t* gui_create_custom_screen(void) {
    lv_obj_t *screen = lv_obj_create(NULL);
    // Custom screen implementation
    return screen;
}
```

### 2. Adding Sensor Drivers:
```c
// Create new sensor driver in GUI/Src/
// Add to CMakeLists.txt source files
// Integrate with SensorTask
```

### 3. Modifying Display:
```c
// Update display_driver.h with new resolution
#define DISPLAY_WIDTH           800
#define DISPLAY_HEIGHT          480

// Update LTDC configuration in display_driver.c
// Adjust framebuffer size accordingly
```

## Troubleshooting

### Common Issues:

1. **Hard Fault**: 
   - Check stack sizes in FreeRTOS tasks
   - Verify SDRAM initialization
   - Enable FPU if using floating point

2. **Display Issues**:
   - Verify LTDC timing parameters
   - Check framebuffer address alignment
   - Ensure DMA2D cache coherency

3. **Performance Issues**:
   - Optimize LVGL buffer sizes
   - Use DMA2D acceleration
   - Adjust task priorities

4. **Memory Issues**:
   - Monitor heap usage
   - Check for memory leaks
   - Optimize LVGL memory usage

### Debug Commands:
```bash
# Memory usage
info heap

# Task information  
info threads

# Register dump
info registers

# Memory dump
x/32x 0xC0000000  # Framebuffer content
```

## Performance Optimization

### 1. LVGL Optimization:
```c
#define LV_MEM_SIZE                 (64U * 1024U)
#define LV_USE_GPU_STM32_DMA2D      1
#define LV_DISP_DEF_REFR_PERIOD     33    // 30 FPS
#define LV_INDEV_DEF_READ_PERIOD    10    // 100 Hz
```

### 2. FreeRTOS Optimization:
- Use appropriate task priorities
- Minimize context switches
- Optimize queue sizes
- Use task notifications when possible

### 3. Hardware Optimization:
- Enable instruction cache
- Enable data cache (with coherency management)
- Use ITCM/DTCM for critical code/data
- Optimize SDRAM timings

## Kết luận

Dự án này cung cấp một nền tảng hoàn chỉnh để phát triển ứng dụng RTOS với GUI cho STM32H753. Framework có thể được mở rộng và tùy chỉnh theo yêu cầu cụ thể của từng ứng dụng.