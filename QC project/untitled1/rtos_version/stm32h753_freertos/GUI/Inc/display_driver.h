/**
  ******************************************************************************
  * @file    display_driver.h
  * @brief   Display driver header for STM32H753 LTDC with RGB565 display
  ******************************************************************************
  */

#ifndef __DISPLAY_DRIVER_H
#define __DISPLAY_DRIVER_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported types ------------------------------------------------------------*/
typedef struct {
    uint16_t width;
    uint16_t height;
    uint16_t *framebuffer;
    uint8_t brightness;
    bool is_initialized;
} display_config_t;

/* Exported constants --------------------------------------------------------*/
#define DISPLAY_WIDTH           640
#define DISPLAY_HEIGHT          480
#define DISPLAY_PIXEL_FORMAT    2  // RGB565 = 2 bytes per pixel
#define DISPLAY_BUFFER_SIZE     (DISPLAY_WIDTH * DISPLAY_HEIGHT * DISPLAY_PIXEL_FORMAT)

/* Frame buffer addresses in external SDRAM */
#define FRAMEBUFFER_ADDRESS     0xC0000000
#define FRAMEBUFFER_SIZE        DISPLAY_BUFFER_SIZE

/* Color definitions for RGB565 */
#define RGB565_BLACK            0x0000
#define RGB565_WHITE            0xFFFF
#define RGB565_RED              0xF800
#define RGB565_GREEN            0x07E0
#define RGB565_BLUE             0x001F
#define RGB565_YELLOW           0xFFE0
#define RGB565_CYAN             0x07FF
#define RGB565_MAGENTA          0xF81F

/* Exported macro ------------------------------------------------------------*/
#define RGB888_TO_RGB565(r, g, b) ((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | (((b) & 0xF8) >> 3))

/* Exported functions prototypes ---------------------------------------------*/
void display_driver_init(void);
void display_driver_deinit(void);

/* Buffer management */
void display_driver_clear(uint16_t color);
void display_driver_fill_rect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color);
void display_driver_draw_pixel(uint16_t x, uint16_t y, uint16_t color);
uint16_t display_driver_get_pixel(uint16_t x, uint16_t y);

/* Display control */
void display_driver_set_brightness(uint8_t brightness);
uint8_t display_driver_get_brightness(void);
void display_driver_on(void);
void display_driver_off(void);

/* LVGL integration */
void display_driver_flush_cb(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p);
void display_driver_wait_cb(lv_disp_drv_t *disp_drv);

/* Frame buffer access */
uint16_t* display_driver_get_framebuffer(void);
void display_driver_swap_buffers(void);

/* Status functions */
bool display_driver_is_initialized(void);
display_config_t* display_driver_get_config(void);

#ifdef __cplusplus
}
#endif

#endif /* __DISPLAY_DRIVER_H */