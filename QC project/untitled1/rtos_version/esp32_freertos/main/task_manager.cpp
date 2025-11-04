#include "task_manager.h"
#include "esp_log.h"
#include "esp_system.h"

static const char *TAG = "TASK_MANAGER";

void task_manager_suspend_all(void)
{
    ESP_LOGI(TAG, "Suspending all tasks");
    
    if (main_task_handle != NULL) {
        vTaskSuspend(main_task_handle);
    }
    
    if (ui_task_handle != NULL) {
        vTaskSuspend(ui_task_handle);
    }
    
    if (display_task_handle != NULL) {
        vTaskSuspend(display_task_handle);
    }
    
    ESP_LOGI(TAG, "All tasks suspended");
}

void task_manager_resume_all(void)
{
    ESP_LOGI(TAG, "Resuming all tasks");
    
    if (main_task_handle != NULL) {
        vTaskResume(main_task_handle);
    }
    
    if (ui_task_handle != NULL) {
        vTaskResume(ui_task_handle);
    }
    
    if (display_task_handle != NULL) {
        vTaskResume(display_task_handle);
    }
    
    ESP_LOGI(TAG, "All tasks resumed");
}

void task_manager_get_status(void)
{
    ESP_LOGI(TAG, "=== Task Status ===");
    
    // Get system information
    uint32_t free_heap = esp_get_free_heap_size();
    uint32_t min_free_heap = esp_get_minimum_free_heap_size();
    
    ESP_LOGI(TAG, "Free heap: %lu bytes", free_heap);
    ESP_LOGI(TAG, "Minimum free heap: %lu bytes", min_free_heap);
    
    // Get task information
    UBaseType_t task_count = uxTaskGetNumberOfTasks();
    ESP_LOGI(TAG, "Total tasks: %d", task_count);
    
    // Check individual task states
    if (main_task_handle != NULL) {
        eTaskState main_state = eTaskGetState(main_task_handle);
        ESP_LOGI(TAG, "Main task state: %d", main_state);
    }
    
    if (ui_task_handle != NULL) {
        eTaskState ui_state = eTaskGetState(ui_task_handle);
        ESP_LOGI(TAG, "UI task state: %d", ui_state);
    }
    
    if (display_task_handle != NULL) {
        eTaskState display_state = eTaskGetState(display_task_handle);
        ESP_LOGI(TAG, "Display task state: %d", display_state);
    }
    
    // Queue status
    if (ui_event_queue != NULL) {
        UBaseType_t queue_items = uxQueueMessagesWaiting(ui_event_queue);
        ESP_LOGI(TAG, "UI event queue items: %d", queue_items);
    }
    
    ESP_LOGI(TAG, "==================");
}