/**
  ******************************************************************************
  * @file    lvgl_port.h
  * @brief   LVGL port header for STM32H753
  ******************************************************************************
  */

#ifndef __LVGL_PORT_H
#define __LVGL_PORT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "lvgl.h"

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/
#define LVGL_TICK_PERIOD    1   // ms

/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
void lvgl_port_init(void);
void lvgl_port_deinit(void);
void lvgl_port_tick_inc(void);

/* Display interface */
void lvgl_port_disp_init(void);
void lvgl_port_disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p);
void lvgl_port_disp_wait(lv_disp_drv_t *disp_drv);

/* Input interface */
void lvgl_port_indev_init(void);
void lvgl_port_indev_read(lv_indev_drv_t *indev_drv, lv_indev_data_t *data);

/* System integration */
void lvgl_port_task_handler(void);
uint32_t lvgl_port_get_tick(void);

#ifdef __cplusplus
}
#endif

#endif /* __LVGL_PORT_H */