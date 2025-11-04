#include "main_window.h"
#include "esp_log.h"
#include <string.h>
#include <stdio.h>

static const char *TAG = "MAIN_WINDOW";

// Main window state
static main_window_state_t window_state = {
    .current_value = 0,
    .is_active = false,
    .title = "Untitled1 RTOS",
    .status = "Initializing..."
};

void main_window_init(void)
{
    ESP_LOGI(TAG, "Initializing main window");
    
    // Initialize window state
    window_state.current_value = 0;
    window_state.is_active = true;
    strcpy(window_state.title, "Untitled1 RTOS Application");
    strcpy(window_state.status, "Ready");
    
    ESP_LOGI(TAG, "Main window initialized");
}

void main_window_update(void)
{
    // This would normally update the display/GUI
    // For RTOS version, we'll log the current state
    ESP_LOGD(TAG, "Window Update - Value: %d, Status: %s", 
             window_state.current_value, window_state.status);
}

void main_window_handle_event(ui_event_t *event)
{
    if (event == NULL) {
        ESP_LOGW(TAG, "Received null event");
        return;
    }
    
    ESP_LOGD(TAG, "Handling UI event type: %d, data: %d", event->type, event->data);
    
    switch (event->type) {
        case UI_EVENT_UPDATE:
            window_state.current_value = event->data;
            snprintf(window_state.status, sizeof(window_state.status), 
                    "Updated: %d", event->data);
            break;
            
        case UI_EVENT_BUTTON_PRESS:
            ESP_LOGI(TAG, "Button press event: %d", event->data);
            snprintf(window_state.status, sizeof(window_state.status), 
                    "Button %d pressed", event->data);
            break;
            
        case UI_EVENT_MENU_SELECT:
            ESP_LOGI(TAG, "Menu select event: %d", event->data);
            snprintf(window_state.status, sizeof(window_state.status), 
                    "Menu item %d selected", event->data);
            break;
            
        case UI_EVENT_SYSTEM_STATUS:
            ESP_LOGI(TAG, "System status event: %s", event->message);
            strncpy(window_state.status, event->message, sizeof(window_state.status) - 1);
            window_state.status[sizeof(window_state.status) - 1] = '\0';
            break;
            
        default:
            ESP_LOGW(TAG, "Unknown event type: %d", event->type);
            break;
    }
}

void main_window_set_title(const char *title)
{
    if (title == NULL) return;
    
    strncpy(window_state.title, title, sizeof(window_state.title) - 1);
    window_state.title[sizeof(window_state.title) - 1] = '\0';
    
    ESP_LOGI(TAG, "Window title set to: %s", window_state.title);
}

void main_window_set_status(const char *status)
{
    if (status == NULL) return;
    
    strncpy(window_state.status, status, sizeof(window_state.status) - 1);
    window_state.status[sizeof(window_state.status) - 1] = '\0';
    
    ESP_LOGD(TAG, "Window status set to: %s", window_state.status);
}

void main_window_show_message(const char *message)
{
    if (message == NULL) return;
    
    ESP_LOGI(TAG, "Message: %s", message);
    
    // Store message as status temporarily
    main_window_set_status(message);
}

main_window_state_t* main_window_get_state(void)
{
    return &window_state;
}

bool main_window_is_active(void)
{
    return window_state.is_active;
}