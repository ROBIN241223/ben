#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

#ifdef __cplusplus
extern "C" {
#endif

// UI Event types
typedef enum {
    UI_EVENT_UPDATE,
    UI_EVENT_BUTTON_PRESS,
    UI_EVENT_MENU_SELECT,
    UI_EVENT_SYSTEM_STATUS
} ui_event_type_t;

// UI Event structure
typedef struct {
    ui_event_type_t type;
    int data;
    char message[32];
} ui_event_t;

// Main window state
typedef struct {
    int current_value;
    bool is_active;
    char title[64];
    char status[128];
} main_window_state_t;

// Function declarations
void main_window_init(void);
void main_window_update(void);
void main_window_handle_event(ui_event_t *event);
void main_window_set_title(const char *title);
void main_window_set_status(const char *status);
void main_window_show_message(const char *message);

// Getter functions
main_window_state_t* main_window_get_state(void);
bool main_window_is_active(void);

#ifdef __cplusplus
}
#endif

#endif // MAIN_WINDOW_H