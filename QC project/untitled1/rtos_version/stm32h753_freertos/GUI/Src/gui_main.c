/**
  ******************************************************************************
  * @file    gui_main.c
  * @brief   Main GUI implementation for STM32H753 RTOS application using LVGL
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "gui_main.h"
#include "display_driver.h"
#include "touch_driver.h"
#include "lvgl_port.h"
#include <stdio.h>
#include <string.h>

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static gui_state_t gui_state = {0};
static lv_obj_t *screens[GUI_SCREEN_COUNT] = {NULL};
static lv_obj_t *status_label = NULL;

/* Main screen objects */
static lv_obj_t *main_temp_label = NULL;
static lv_obj_t *main_humidity_label = NULL;
static lv_obj_t *main_pressure_label = NULL;
static lv_obj_t *main_uptime_label = NULL;

/* Sensor screen objects */
static lv_obj_t *sensor_chart = NULL;
static lv_obj_t *sensor_temp_arc = NULL;
static lv_obj_t *sensor_hum_arc = NULL;

/* Settings screen objects */
static lv_obj_t *settings_brightness_slider = NULL;
static lv_obj_t *settings_refresh_switch = NULL;

/* Private function prototypes -----------------------------------------------*/
static void gui_init_styles(void);
static void gui_create_navigation_bar(lv_obj_t *parent);
static void gui_update_display_task(void);

/* Event callbacks */
static void nav_btn_event_cb(lv_event_t *e);
static void settings_event_cb(lv_event_t *e);

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Initialize GUI subsystem
  * @retval None
  */
void gui_main_init(void)
{
    /* Initialize LVGL */
    lv_init();
    
    /* Initialize display driver */
    display_driver_init();
    
    /* Initialize touch driver */
    touch_driver_init();
    
    /* Initialize LVGL port */
    lvgl_port_init();
    
    /* Initialize styles */
    gui_init_styles();
    
    /* Create screens */
    screens[GUI_SCREEN_MAIN] = gui_create_main_screen();
    screens[GUI_SCREEN_SENSOR] = gui_create_sensor_screen();
    screens[GUI_SCREEN_SETTINGS] = gui_create_settings_screen();
    
    /* Set initial screen */
    gui_state.current_screen = GUI_SCREEN_MAIN;
    lv_scr_load(screens[GUI_SCREEN_MAIN]);
    
    /* Initialize state */
    gui_state.is_initialized = true;
    gui_state.last_update_time = HAL_GetTick();
    gui_state.sensor_temperature = 25.0f;
    gui_state.sensor_humidity = 50.0f;
    gui_state.sensor_pressure = 1013.25f;
    gui_state.system_uptime = 0;
    gui_state.free_heap = 0;
    
    /* Set initial status */
    gui_set_status_message("System Ready");
}

/**
  * @brief  GUI main update function
  * @retval None
  */
void gui_main_update(void)
{
    if (!gui_state.is_initialized) {
        return;
    }
    
    uint32_t current_time = HAL_GetTick();
    
    /* Update display at specified rate */
    if (current_time - gui_state.last_update_time >= GUI_UPDATE_PERIOD) {
        lv_timer_handler();
        gui_state.last_update_time = current_time;
    }
}

/**
  * @brief  GUI task function for FreeRTOS
  * @param  argument: Not used
  * @retval None
  */
void gui_task_function(void *argument)
{
    gui_event_t event;
    
    /* Infinite loop */
    for(;;)
    {
        /* Check for GUI events */
        if (osMessageQueueGet(guiEventQueue, &event, NULL, 10) == osOK) {
            gui_handle_event(&event);
        }
        
        /* Update GUI */
        gui_main_update();
        
        osDelay(10); // Small delay to prevent watchdog issues
    }
}

/**
  * @brief  Initialize GUI styles
  * @retval None
  */
static void gui_init_styles(void)
{
    /* Set default theme */
    lv_theme_t *theme = lv_theme_default_init(NULL, 
                                              GUI_COLOR_PRIMARY, 
                                              GUI_COLOR_SECONDARY,
                                              true, 
                                              LV_FONT_DEFAULT);
    lv_disp_set_theme(NULL, theme);
}

/**
  * @brief  Create main screen
  * @retval Screen object
  */
lv_obj_t* gui_create_main_screen(void)
{
    lv_obj_t *screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screen, GUI_COLOR_BACKGROUND, 0);
    
    /* Title */
    lv_obj_t *title = lv_label_create(screen);
    lv_label_set_text(title, "STM32H753 RTOS Application");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_24, 0);
    lv_obj_set_style_text_color(title, lv_color_white(), 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 20);
    
    /* Temperature display */
    lv_obj_t *temp_container = lv_obj_create(screen);
    lv_obj_set_size(temp_container, 180, 80);
    lv_obj_align(temp_container, LV_ALIGN_CENTER, -200, -50);
    lv_obj_set_style_bg_color(temp_container, GUI_COLOR_PRIMARY, 0);
    lv_obj_set_style_radius(temp_container, 10, 0);
    
    lv_obj_t *temp_title = lv_label_create(temp_container);
    lv_label_set_text(temp_title, "Temperature");
    lv_obj_set_style_text_color(temp_title, lv_color_white(), 0);
    lv_obj_align(temp_title, LV_ALIGN_TOP_MID, 0, 10);
    
    main_temp_label = lv_label_create(temp_container);
    lv_label_set_text(main_temp_label, "25.0°C");
    lv_obj_set_style_text_font(main_temp_label, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(main_temp_label, lv_color_white(), 0);
    lv_obj_align(main_temp_label, LV_ALIGN_CENTER, 0, 10);
    
    /* Humidity display */
    lv_obj_t *hum_container = lv_obj_create(screen);
    lv_obj_set_size(hum_container, 180, 80);
    lv_obj_align(hum_container, LV_ALIGN_CENTER, 0, -50);
    lv_obj_set_style_bg_color(hum_container, GUI_COLOR_SUCCESS, 0);
    lv_obj_set_style_radius(hum_container, 10, 0);
    
    lv_obj_t *hum_title = lv_label_create(hum_container);
    lv_label_set_text(hum_title, "Humidity");
    lv_obj_set_style_text_color(hum_title, lv_color_white(), 0);
    lv_obj_align(hum_title, LV_ALIGN_TOP_MID, 0, 10);
    
    main_humidity_label = lv_label_create(hum_container);
    lv_label_set_text(main_humidity_label, "50%");
    lv_obj_set_style_text_font(main_humidity_label, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(main_humidity_label, lv_color_white(), 0);
    lv_obj_align(main_humidity_label, LV_ALIGN_CENTER, 0, 10);
    
    /* Pressure display */
    lv_obj_t *press_container = lv_obj_create(screen);
    lv_obj_set_size(press_container, 180, 80);
    lv_obj_align(press_container, LV_ALIGN_CENTER, 200, -50);
    lv_obj_set_style_bg_color(press_container, GUI_COLOR_WARNING, 0);
    lv_obj_set_style_radius(press_container, 10, 0);
    
    lv_obj_t *press_title = lv_label_create(press_container);
    lv_label_set_text(press_title, "Pressure");
    lv_obj_set_style_text_color(press_title, lv_color_white(), 0);
    lv_obj_align(press_title, LV_ALIGN_TOP_MID, 0, 10);
    
    main_pressure_label = lv_label_create(press_container);
    lv_label_set_text(main_pressure_label, "1013 hPa");
    lv_obj_set_style_text_font(main_pressure_label, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_color(main_pressure_label, lv_color_white(), 0);
    lv_obj_align(main_pressure_label, LV_ALIGN_CENTER, 0, 10);
    
    /* System uptime */
    main_uptime_label = lv_label_create(screen);
    lv_label_set_text(main_uptime_label, "Uptime: 00:00:00");
    lv_obj_set_style_text_color(main_uptime_label, lv_color_white(), 0);
    lv_obj_align(main_uptime_label, LV_ALIGN_BOTTOM_LEFT, 20, -60);
    
    /* Create navigation bar */
    gui_create_navigation_bar(screen);
    
    /* Status bar */
    status_label = lv_label_create(screen);
    lv_label_set_text(status_label, "Ready");
    lv_obj_set_style_text_color(status_label, GUI_COLOR_SUCCESS, 0);
    lv_obj_align(status_label, LV_ALIGN_BOTTOM_RIGHT, -20, -10);
    
    return screen;
}

/**
  * @brief  Create sensor screen
  * @retval Screen object
  */
lv_obj_t* gui_create_sensor_screen(void)
{
    lv_obj_t *screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screen, GUI_COLOR_BACKGROUND, 0);
    
    /* Title */
    lv_obj_t *title = lv_label_create(screen);
    lv_label_set_text(title, "Sensor Data");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_24, 0);
    lv_obj_set_style_text_color(title, lv_color_white(), 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 20);
    
    /* Temperature arc */
    sensor_temp_arc = lv_arc_create(screen);
    lv_obj_set_size(sensor_temp_arc, 150, 150);
    lv_obj_align(sensor_temp_arc, LV_ALIGN_CENTER, -150, -30);
    lv_arc_set_range(sensor_temp_arc, 0, 50);
    lv_arc_set_value(sensor_temp_arc, 25);
    lv_obj_set_style_arc_color(sensor_temp_arc, GUI_COLOR_ERROR, LV_PART_INDICATOR);
    
    lv_obj_t *temp_arc_label = lv_label_create(sensor_temp_arc);
    lv_label_set_text(temp_arc_label, "25°C");
    lv_obj_set_style_text_color(temp_arc_label, lv_color_white(), 0);
    lv_obj_center(temp_arc_label);
    
    /* Humidity arc */
    sensor_hum_arc = lv_arc_create(screen);
    lv_obj_set_size(sensor_hum_arc, 150, 150);
    lv_obj_align(sensor_hum_arc, LV_ALIGN_CENTER, 150, -30);
    lv_arc_set_range(sensor_hum_arc, 0, 100);
    lv_arc_set_value(sensor_hum_arc, 50);
    lv_obj_set_style_arc_color(sensor_hum_arc, GUI_COLOR_SUCCESS, LV_PART_INDICATOR);
    
    lv_obj_t *hum_arc_label = lv_label_create(sensor_hum_arc);
    lv_label_set_text(hum_arc_label, "50%");
    lv_obj_set_style_text_color(hum_arc_label, lv_color_white(), 0);
    lv_obj_center(hum_arc_label);
    
    /* Create navigation bar */
    gui_create_navigation_bar(screen);
    
    return screen;
}

/**
  * @brief  Create settings screen
  * @retval Screen object
  */
lv_obj_t* gui_create_settings_screen(void)
{
    lv_obj_t *screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screen, GUI_COLOR_BACKGROUND, 0);
    
    /* Title */
    lv_obj_t *title = lv_label_create(screen);
    lv_label_set_text(title, "Settings");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_24, 0);
    lv_obj_set_style_text_color(title, lv_color_white(), 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 20);
    
    /* Brightness setting */
    lv_obj_t *brightness_label = lv_label_create(screen);
    lv_label_set_text(brightness_label, "Display Brightness");
    lv_obj_set_style_text_color(brightness_label, lv_color_white(), 0);
    lv_obj_align(brightness_label, LV_ALIGN_TOP_LEFT, 50, 80);
    
    settings_brightness_slider = lv_slider_create(screen);
    lv_obj_set_size(settings_brightness_slider, 200, 20);
    lv_obj_align(settings_brightness_slider, LV_ALIGN_TOP_LEFT, 50, 110);
    lv_slider_set_range(settings_brightness_slider, 10, 100);
    lv_slider_set_value(settings_brightness_slider, 80, LV_ANIM_OFF);
    lv_obj_add_event_cb(settings_brightness_slider, settings_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
    
    /* Auto refresh setting */
    lv_obj_t *refresh_label = lv_label_create(screen);
    lv_label_set_text(refresh_label, "Auto Refresh");
    lv_obj_set_style_text_color(refresh_label, lv_color_white(), 0);
    lv_obj_align(refresh_label, LV_ALIGN_TOP_LEFT, 50, 160);
    
    settings_refresh_switch = lv_switch_create(screen);
    lv_obj_align(settings_refresh_switch, LV_ALIGN_TOP_LEFT, 200, 155);
    lv_obj_add_state(settings_refresh_switch, LV_STATE_CHECKED);
    lv_obj_add_event_cb(settings_refresh_switch, settings_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
    
    /* Create navigation bar */
    gui_create_navigation_bar(screen);
    
    return screen;
}

/**
  * @brief  Create navigation bar
  * @param  parent: Parent object
  * @retval None
  */
static void gui_create_navigation_bar(lv_obj_t *parent)
{
    lv_obj_t *nav_bar = lv_obj_create(parent);
    lv_obj_set_size(nav_bar, LV_PCT(100), 60);
    lv_obj_align(nav_bar, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_set_style_bg_color(nav_bar, GUI_COLOR_SECONDARY, 0);
    lv_obj_set_style_radius(nav_bar, 0, 0);
    
    /* Main button */
    lv_obj_t *main_btn = lv_btn_create(nav_bar);
    lv_obj_set_size(main_btn, 100, 40);
    lv_obj_align(main_btn, LV_ALIGN_LEFT_MID, 20, 0);
    lv_obj_add_event_cb(main_btn, nav_btn_event_cb, LV_EVENT_CLICKED, (void*)GUI_SCREEN_MAIN);
    
    lv_obj_t *main_label = lv_label_create(main_btn);
    lv_label_set_text(main_label, "Main");
    lv_obj_center(main_label);
    
    /* Sensor button */
    lv_obj_t *sensor_btn = lv_btn_create(nav_bar);
    lv_obj_set_size(sensor_btn, 100, 40);
    lv_obj_align(sensor_btn, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(sensor_btn, nav_btn_event_cb, LV_EVENT_CLICKED, (void*)GUI_SCREEN_SENSOR);
    
    lv_obj_t *sensor_label = lv_label_create(sensor_btn);
    lv_label_set_text(sensor_label, "Sensors");
    lv_obj_center(sensor_label);
    
    /* Settings button */
    lv_obj_t *settings_btn = lv_btn_create(nav_bar);
    lv_obj_set_size(settings_btn, 100, 40);
    lv_obj_align(settings_btn, LV_ALIGN_RIGHT_MID, -20, 0);
    lv_obj_add_event_cb(settings_btn, nav_btn_event_cb, LV_EVENT_CLICKED, (void*)GUI_SCREEN_SETTINGS);
    
    lv_obj_t *settings_label = lv_label_create(settings_btn);
    lv_label_set_text(settings_label, "Settings");
    lv_obj_center(settings_label);
}

/**
  * @brief  Show specified screen
  * @param  screen: Screen to show
  * @retval None
  */
void gui_show_screen(gui_screen_t screen)
{
    if (screen < GUI_SCREEN_COUNT && screens[screen] != NULL) {
        gui_state.current_screen = screen;
        lv_scr_load_anim(screens[screen], LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);
    }
}

/**
  * @brief  Get current screen
  * @retval Current screen
  */
gui_screen_t gui_get_current_screen(void)
{
    return gui_state.current_screen;
}

/**
  * @brief  Update sensor data on GUI
  * @param  temperature: Temperature value
  * @param  humidity: Humidity value
  * @param  pressure: Pressure value
  * @retval None
  */
void gui_update_sensor_data(float temperature, float humidity, float pressure)
{
    gui_state.sensor_temperature = temperature;
    gui_state.sensor_humidity = humidity;
    gui_state.sensor_pressure = pressure;
    
    char buffer[32];
    
    /* Update main screen */
    if (main_temp_label) {
        snprintf(buffer, sizeof(buffer), "%.1f°C", temperature);
        lv_label_set_text(main_temp_label, buffer);
    }
    
    if (main_humidity_label) {
        snprintf(buffer, sizeof(buffer), "%.0f%%", humidity);
        lv_label_set_text(main_humidity_label, buffer);
    }
    
    if (main_pressure_label) {
        snprintf(buffer, sizeof(buffer), "%.0f hPa", pressure);
        lv_label_set_text(main_pressure_label, buffer);
    }
    
    /* Update sensor screen arcs */
    if (sensor_temp_arc) {
        lv_arc_set_value(sensor_temp_arc, (int)temperature);
    }
    
    if (sensor_hum_arc) {
        lv_arc_set_value(sensor_hum_arc, (int)humidity);
    }
}

/**
  * @brief  Update system data on GUI
  * @param  uptime: System uptime in seconds
  * @param  free_heap: Free heap size
  * @retval None
  */
void gui_update_system_data(uint32_t uptime, uint32_t free_heap)
{
    gui_state.system_uptime = uptime;
    gui_state.free_heap = free_heap;
    
    if (main_uptime_label) {
        char buffer[32];
        uint32_t hours = uptime / 3600;
        uint32_t minutes = (uptime % 3600) / 60;
        uint32_t seconds = uptime % 60;
        
        snprintf(buffer, sizeof(buffer), "Uptime: %02lu:%02lu:%02lu", hours, minutes, seconds);
        lv_label_set_text(main_uptime_label, buffer);
    }
}

/**
  * @brief  Handle GUI events
  * @param  event: Event to handle
  * @retval None
  */
void gui_handle_event(gui_event_t *event)
{
    if (!event) return;
    
    switch (event->type) {
        case GUI_EVENT_SENSOR_UPDATE:
            /* Get sensor data from queue */
            sensor_data_t sensor_data;
            if (osMessageQueueGet(sensorDataQueue, &sensor_data, NULL, 0) == osOK) {
                gui_update_sensor_data(sensor_data.temperature, 
                                     sensor_data.humidity, 
                                     sensor_data.pressure);
            }
            break;
            
        case GUI_EVENT_SYSTEM_UPDATE:
            gui_update_system_data(HAL_GetTick() / 1000, xPortGetFreeHeapSize());
            break;
            
        case GUI_EVENT_USER_INPUT:
            /* Handle user input events */
            break;
            
        case GUI_EVENT_SCREEN_CHANGE:
            gui_show_screen((gui_screen_t)event->data);
            break;
            
        case GUI_EVENT_ERROR:
            gui_set_status_message("Error occurred");
            break;
            
        default:
            break;
    }
}

/**
  * @brief  Set status message
  * @param  message: Status message
  * @retval None
  */
void gui_set_status_message(const char *message)
{
    if (status_label && message) {
        lv_label_set_text(status_label, message);
    }
}

/**
  * @brief  Show popup message
  * @param  title: Popup title
  * @param  message: Popup message
  * @retval None
  */
void gui_show_popup(const char *title, const char *message)
{
    lv_obj_t *popup = lv_msgbox_create(NULL, title, message, NULL, true);
    lv_obj_center(popup);
}

/**
  * @brief  Navigation button event callback
  * @param  e: Event
  * @retval None
  */
static void nav_btn_event_cb(lv_event_t *e)
{
    gui_screen_t screen = (gui_screen_t)lv_event_get_user_data(e);
    gui_show_screen(screen);
}

/**
  * @brief  Settings event callback
  * @param  e: Event
  * @retval None
  */
static void settings_event_cb(lv_event_t *e)
{
    lv_obj_t *obj = lv_event_get_target(e);
    
    if (obj == settings_brightness_slider) {
        int32_t value = lv_slider_get_value(obj);
        /* Apply brightness setting */
        display_driver_set_brightness(value);
    }
    else if (obj == settings_refresh_switch) {
        bool enabled = lv_obj_has_state(obj, LV_STATE_CHECKED);
        /* Apply auto refresh setting */
        // TODO: Implement auto refresh control
    }
}