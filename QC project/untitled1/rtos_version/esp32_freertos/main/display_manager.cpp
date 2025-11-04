#include "display_manager.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include <string.h>
#include <stdio.h>

static const char *TAG = "DISPLAY_MANAGER";

// Display state
static bool display_initialized = false;
static bool display_powered = false;
static uint8_t display_brightness = 128;
static uint8_t display_buffer[DISPLAY_BUFFER_SIZE];

// SPI device handle (for SSD1306 OLED display example)
static spi_device_handle_t spi_device = NULL;

void display_manager_init(void)
{
    ESP_LOGI(TAG, "Initializing display manager");
    
    // Initialize display buffer
    memset(display_buffer, 0, DISPLAY_BUFFER_SIZE);
    
    // Configure SPI for display (example for SSD1306)
    spi_bus_config_t bus_config = {
        .miso_io_num = -1,
        .mosi_io_num = GPIO_NUM_23,
        .sclk_io_num = GPIO_NUM_18,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = DISPLAY_BUFFER_SIZE
    };
    
    spi_device_interface_config_t device_config = {
        .clock_speed_hz = 10000000,  // 10 MHz
        .mode = 0,
        .spics_io_num = GPIO_NUM_5,
        .queue_size = 7,
    };
    
    // Initialize SPI bus
    esp_err_t ret = spi_bus_initialize(VSPI_HOST, &bus_config, 1);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize SPI bus: %s", esp_err_to_name(ret));
        return;
    }
    
    // Add device to SPI bus
    ret = spi_bus_add_device(VSPI_HOST, &device_config, &spi_device);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to add SPI device: %s", esp_err_to_name(ret));
        return;
    }
    
    display_initialized = true;
    display_powered = true;
    
    // Clear display
    display_manager_clear();
    
    ESP_LOGI(TAG, "Display manager initialized successfully");
}

void display_manager_update(app_state_t *state)
{
    if (!display_initialized || !display_powered || state == NULL) {
        return;
    }
    
    // Clear display buffer
    display_manager_clear();
    
    // Update display with application state
    char temp_buffer[64];
    
    // Show title
    display_manager_show_text("Untitled1 RTOS", 0, 0);
    
    // Show WiFi status
    const char *wifi_status = state->wifi_connected ? "WiFi: ON" : "WiFi: OFF";
    display_manager_show_text(wifi_status, 0, 16);
    
    // Show sensor value
    snprintf(temp_buffer, sizeof(temp_buffer), "Sensor: %d", state->sensor_value);
    display_manager_show_text(temp_buffer, 0, 32);
    
    // Show status message
    display_manager_show_text(state->status_message, 0, 48);
    
    ESP_LOGD(TAG, "Display updated - Sensor: %d, WiFi: %s", 
             state->sensor_value, wifi_status);
    
    // Here you would normally send the buffer to the actual display
    // For simulation, we'll just log the content
}

void display_manager_clear(void)
{
    if (!display_initialized) return;
    
    memset(display_buffer, 0, DISPLAY_BUFFER_SIZE);
    ESP_LOGD(TAG, "Display buffer cleared");
}

void display_manager_show_text(const char *text, int x, int y)
{
    if (!display_initialized || text == NULL) return;
    
    // This is a simplified text rendering function
    // In a real implementation, you would have font rendering here
    ESP_LOGD(TAG, "Drawing text '%s' at (%d, %d)", text, x, y);
    
    // For simulation purposes, we'll just log the text placement
    // Real implementation would draw to display_buffer
}

void display_manager_show_value(int value, int x, int y)
{
    char value_str[16];
    snprintf(value_str, sizeof(value_str), "%d", value);
    display_manager_show_text(value_str, x, y);
}

void display_manager_show_status(const char *status)
{
    if (status == NULL) return;
    
    display_manager_show_text(status, 0, DISPLAY_HEIGHT - 16);
    ESP_LOGI(TAG, "Status: %s", status);
}

void display_manager_set_brightness(uint8_t brightness)
{
    display_brightness = brightness;
    ESP_LOGI(TAG, "Display brightness set to: %d", brightness);
    
    // Here you would send brightness command to the actual display
}

bool display_manager_is_initialized(void)
{
    return display_initialized;
}

void display_manager_power_on(void)
{
    if (!display_initialized) return;
    
    display_powered = true;
    ESP_LOGI(TAG, "Display powered on");
    
    // Here you would send power on command to the actual display
}

void display_manager_power_off(void)
{
    if (!display_initialized) return;
    
    display_powered = false;
    ESP_LOGI(TAG, "Display powered off");
    
    // Here you would send power off command to the actual display
}