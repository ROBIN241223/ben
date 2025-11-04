/**
  ******************************************************************************
  * @file    lvgl_port.c
  * @brief   LVGL port implementation for STM32H753
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "lvgl_port.h"
#include "display_driver.h"
#include "touch_driver.h"

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/
#define LVGL_BUFFER_SIZE    (DISPLAY_WIDTH * 32)  // 32 lines buffer

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static lv_disp_drv_t disp_drv;
static lv_disp_t *disp;
static lv_indev_drv_t indev_drv;
static lv_indev_t *indev;

/* Display buffers */
static lv_color_t buf_1[LVGL_BUFFER_SIZE];
static lv_color_t buf_2[LVGL_BUFFER_SIZE];
static lv_disp_draw_buf_t disp_buf;

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Initialize LVGL port
  * @retval None
  */
void lvgl_port_init(void)
{
    /* Initialize LVGL */
    lv_init();
    
    /* Initialize display interface */
    lvgl_port_disp_init();
    
    /* Initialize input interface */
    lvgl_port_indev_init();
    
    /* Initialize tick interface */
    // Tick is handled by SysTick in FreeRTOS
}

/**
  * @brief  Deinitialize LVGL port
  * @retval None
  */
void lvgl_port_deinit(void)
{
    /* Clean up LVGL resources */
    if (disp) {
        lv_disp_remove(disp);
        disp = NULL;
    }
    
    if (indev) {
        lv_indev_delete(indev);
        indev = NULL;
    }
}

/**
  * @brief  Initialize display interface
  * @retval None
  */
void lvgl_port_disp_init(void)
{
    /* Initialize display buffer */
    lv_disp_draw_buf_init(&disp_buf, buf_1, buf_2, LVGL_BUFFER_SIZE);
    
    /* Initialize display driver */
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = DISPLAY_WIDTH;
    disp_drv.ver_res = DISPLAY_HEIGHT;
    disp_drv.flush_cb = lvgl_port_disp_flush;
    disp_drv.wait_cb = lvgl_port_disp_wait;
    disp_drv.draw_buf = &disp_buf;
    
    /* Enable partial refresh for better performance */
    disp_drv.full_refresh = 0;
    
    /* Register display driver */
    disp = lv_disp_drv_register(&disp_drv);
}

/**
  * @brief  Display flush callback for LVGL
  * @param  disp_drv: Display driver
  * @param  area: Area to flush
  * @param  color_p: Color data
  * @retval None
  */
void lvgl_port_disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p)
{
    /* Use display driver flush function */
    display_driver_flush_cb(disp_drv, area, color_p);
}

/**
  * @brief  Display wait callback for LVGL
  * @param  disp_drv: Display driver
  * @retval None
  */
void lvgl_port_disp_wait(lv_disp_drv_t *disp_drv)
{
    /* Use display driver wait function */
    display_driver_wait_cb(disp_drv);
}

/**
  * @brief  Initialize input device interface
  * @retval None
  */
void lvgl_port_indev_init(void)
{
    /* Initialize input device driver */
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = lvgl_port_indev_read;
    
    /* Register input device */
    indev = lv_indev_drv_register(&indev_drv);
}

/**
  * @brief  Input device read callback for LVGL
  * @param  indev_drv: Input device driver
  * @param  data: Input data
  * @retval None
  */
void lvgl_port_indev_read(lv_indev_drv_t *indev_drv, lv_indev_data_t *data)
{
    touch_data_t touch_data;
    
    /* Read touch data */
    if (touch_driver_read(&touch_data) == 0 && touch_data.pressed) {
        data->state = LV_INDEV_STATE_PRESSED;
        data->point.x = touch_data.x;
        data->point.y = touch_data.y;
    } else {
        data->state = LV_INDEV_STATE_RELEASED;
    }
}

/**
  * @brief  LVGL task handler
  * @retval None
  */
void lvgl_port_task_handler(void)
{
    lv_timer_handler();
}

/**
  * @brief  Get system tick for LVGL
  * @retval Current tick in milliseconds
  */
uint32_t lvgl_port_get_tick(void)
{
    return HAL_GetTick();
}

/**
  * @brief  Increment LVGL tick (called from SysTick)
  * @retval None
  */
void lvgl_port_tick_inc(void)
{
    lv_tick_inc(LVGL_TICK_PERIOD);
}