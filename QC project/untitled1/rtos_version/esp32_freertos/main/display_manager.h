#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Display configuration
#define DISPLAY_WIDTH   128
#define DISPLAY_HEIGHT  64
#define DISPLAY_BUFFER_SIZE (DISPLAY_WIDTH * DISPLAY_HEIGHT / 8)

// Application state structure (forward declaration)
typedef struct {
    bool wifi_connected;
    int sensor_value;
    char status_message[64];
} app_state_t;

// Display functions
void display_manager_init(void);
void display_manager_update(app_state_t *state);
void display_manager_clear(void);
void display_manager_show_text(const char *text, int x, int y);
void display_manager_show_value(int value, int x, int y);
void display_manager_show_status(const char *status);
void display_manager_set_brightness(uint8_t brightness);

// Display state functions
bool display_manager_is_initialized(void);
void display_manager_power_on(void);
void display_manager_power_off(void);

#ifdef __cplusplus
}
#endif

#endif // DISPLAY_MANAGER_H