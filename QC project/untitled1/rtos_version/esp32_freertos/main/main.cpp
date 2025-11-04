#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "esp_system.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include "esp_log.h"
#include "driver/gpio.h"

#include "main_window.h"
#include "task_manager.h"
#include "display_manager.h"

static const char *TAG = "MAIN";

// Task handles
TaskHandle_t main_task_handle = NULL;
TaskHandle_t ui_task_handle = NULL;
TaskHandle_t display_task_handle = NULL;

// Queues and semaphores
QueueHandle_t ui_event_queue = NULL;
SemaphoreHandle_t display_mutex = NULL;

// Application state
typedef struct {
    bool wifi_connected;
    int sensor_value;
    char status_message[64];
} app_state_t;

static app_state_t app_state = {0};

void app_main(void)
{
    ESP_LOGI(TAG, "Starting Untitled1 RTOS Application");
    
    // Initialize NVS
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
    
    // Initialize WiFi
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();
    
    // Create queues and semaphores
    ui_event_queue = xQueueCreate(10, sizeof(ui_event_t));
    display_mutex = xSemaphoreCreateMutex();
    
    if (ui_event_queue == NULL || display_mutex == NULL) {
        ESP_LOGE(TAG, "Failed to create queues/semaphores");
        return;
    }
    
    // Initialize display manager
    display_manager_init();
    
    // Create tasks
    xTaskCreate(
        main_task,
        "main_task",
        CONFIG_MAIN_TASK_STACK_SIZE,
        NULL,
        CONFIG_MAIN_TASK_PRIORITY,
        &main_task_handle
    );
    
    xTaskCreate(
        ui_task,
        "ui_task",
        4096,
        NULL,
        CONFIG_MAIN_TASK_PRIORITY - 1,
        &ui_task_handle
    );
    
    xTaskCreate(
        display_task,
        "display_task",
        4096,
        NULL,
        CONFIG_MAIN_TASK_PRIORITY - 2,
        &display_task_handle
    );
    
    ESP_LOGI(TAG, "All tasks created successfully");
    
    // Initialize main window
    main_window_init();
    
    ESP_LOGI(TAG, "Application initialized, entering main loop");
}

void main_task(void *parameters)
{
    ESP_LOGI(TAG, "Main task started");
    
    TickType_t last_wake_time = xTaskGetTickCount();
    
    while (1) {
        // Main application logic here
        
        // Update application state
        app_state.sensor_value = (app_state.sensor_value + 1) % 100;
        snprintf(app_state.status_message, sizeof(app_state.status_message), 
                "Sensor: %d", app_state.sensor_value);
        
        // Send UI update event
        ui_event_t event = {
            .type = UI_EVENT_UPDATE,
            .data = app_state.sensor_value
        };
        
        if (xQueueSend(ui_event_queue, &event, pdMS_TO_TICKS(10)) != pdTRUE) {
            ESP_LOGW(TAG, "Failed to send UI event");
        }
        
        // Task delay with precise timing
        vTaskDelayUntil(&last_wake_time, pdMS_TO_TICKS(1000));
    }
}

void ui_task(void *parameters)
{
    ESP_LOGI(TAG, "UI task started");
    
    ui_event_t event;
    
    while (1) {
        // Wait for UI events
        if (xQueueReceive(ui_event_queue, &event, pdMS_TO_TICKS(CONFIG_UI_UPDATE_PERIOD_MS)) == pdTRUE) {
            // Process UI event
            main_window_handle_event(&event);
        }
        
        // Regular UI update
        main_window_update();
        
        vTaskDelay(pdMS_TO_TICKS(CONFIG_UI_UPDATE_PERIOD_MS));
    }
}

void display_task(void *parameters)
{
    ESP_LOGI(TAG, "Display task started");
    
    while (1) {
        // Take display mutex
        if (xSemaphoreTake(display_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
            // Update display
            display_manager_update(&app_state);
            
            // Release mutex
            xSemaphoreGive(display_mutex);
        }
        
        vTaskDelay(pdMS_TO_TICKS(50)); // 20 FPS
    }
}