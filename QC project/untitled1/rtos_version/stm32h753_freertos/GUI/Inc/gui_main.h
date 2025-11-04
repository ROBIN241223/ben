/**
  ******************************************************************************
  * @file    gui_main.h
  * @brief   Main GUI interface header for STM32H753 RTOS application
  ******************************************************************************
  */

#ifndef __GUI_MAIN_H
#define __GUI_MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "lvgl.h"

/* Exported types ------------------------------------------------------------*/
typedef enum {
    GUI_SCREEN_MAIN = 0,
    GUI_SCREEN_SENSOR,
    GUI_SCREEN_SETTINGS,
    GUI_SCREEN_COUNT
} gui_screen_t;

typedef struct {
    gui_screen_t current_screen;
    bool is_initialized;
    uint32_t last_update_time;
    float sensor_temperature;
    float sensor_humidity;
    float sensor_pressure;
    uint32_t system_uptime;
    uint32_t free_heap;
} gui_state_t;

/* Exported constants --------------------------------------------------------*/
#define GUI_SCREEN_WIDTH    640
#define GUI_SCREEN_HEIGHT   480
#define GUI_UPDATE_PERIOD   33  // ~30 FPS

/* Color definitions */
#define GUI_COLOR_BACKGROUND    LV_COLOR_MAKE(0x20, 0x30, 0x40)
#define GUI_COLOR_PRIMARY       LV_COLOR_MAKE(0x00, 0x7A, 0xCC)
#define GUI_COLOR_SECONDARY     LV_COLOR_MAKE(0x66, 0x66, 0x66)
#define GUI_COLOR_SUCCESS       LV_COLOR_MAKE(0x28, 0xA7, 0x45)
#define GUI_COLOR_WARNING       LV_COLOR_MAKE(0xFF, 0xC1, 0x07)
#define GUI_COLOR_ERROR         LV_COLOR_MAKE(0xDC, 0x35, 0x45)

/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
void gui_main_init(void);
void gui_main_update(void);
void gui_task_function(void *argument);

/* Screen management */
void gui_show_screen(gui_screen_t screen);
gui_screen_t gui_get_current_screen(void);

/* Data update functions */
void gui_update_sensor_data(float temperature, float humidity, float pressure);
void gui_update_system_data(uint32_t uptime, uint32_t free_heap);

/* Event handling */
void gui_handle_event(gui_event_t *event);

/* Screen creation functions */
lv_obj_t* gui_create_main_screen(void);
lv_obj_t* gui_create_sensor_screen(void);
lv_obj_t* gui_create_settings_screen(void);

/* Utility functions */
void gui_set_status_message(const char *message);
void gui_show_popup(const char *title, const char *message);

#ifdef __cplusplus
}
#endif

#endif /* __GUI_MAIN_H */