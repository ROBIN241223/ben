/**
  ******************************************************************************
  * @file    display_driver.c
  * @brief   Display driver implementation for STM32H753 with LTDC
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "display_driver.h"
#include "lvgl.h"
#include <string.h>

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static display_config_t display_config = {0};
static uint16_t *framebuffer = (uint16_t*)FRAMEBUFFER_ADDRESS;

/* External variables --------------------------------------------------------*/
extern LTDC_HandleTypeDef hltdc;
extern DMA2D_HandleTypeDef hdma2d;

/* Private function prototypes -----------------------------------------------*/
static void display_driver_ltdc_config(void);
static void display_driver_dma2d_config(void);

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Initialize display driver
  * @retval None
  */
void display_driver_init(void)
{
    /* Initialize display configuration */
    display_config.width = DISPLAY_WIDTH;
    display_config.height = DISPLAY_HEIGHT;
    display_config.framebuffer = framebuffer;
    display_config.brightness = 80;
    display_config.is_initialized = false;
    
    /* Configure LTDC */
    display_driver_ltdc_config();
    
    /* Configure DMA2D for hardware acceleration */
    display_driver_dma2d_config();
    
    /* Clear framebuffer */
    display_driver_clear(RGB565_BLACK);
    
    /* Enable display */
    display_driver_on();
    
    display_config.is_initialized = true;
}

/**
  * @brief  Deinitialize display driver
  * @retval None
  */
void display_driver_deinit(void)
{
    display_driver_off();
    display_config.is_initialized = false;
}

/**
  * @brief  Configure LTDC layer
  * @retval None
  */
static void display_driver_ltdc_config(void)
{
    LTDC_LayerCfgTypeDef pLayerCfg = {0};
    
    /* Configure layer 1 */
    pLayerCfg.WindowX0 = 0;
    pLayerCfg.WindowX1 = DISPLAY_WIDTH;
    pLayerCfg.WindowY0 = 0;
    pLayerCfg.WindowY1 = DISPLAY_HEIGHT;
    pLayerCfg.PixelFormat = LTDC_PIXEL_FORMAT_RGB565;
    pLayerCfg.Alpha = 255;
    pLayerCfg.Alpha0 = 0;
    pLayerCfg.BlendingFactor1 = LTDC_BLENDING_FACTOR1_PAxCA;
    pLayerCfg.BlendingFactor2 = LTDC_BLENDING_FACTOR2_PAxCA;
    pLayerCfg.FBStartAdress = FRAMEBUFFER_ADDRESS;
    pLayerCfg.ImageWidth = DISPLAY_WIDTH;
    pLayerCfg.ImageHeight = DISPLAY_HEIGHT;
    pLayerCfg.Backcolor.Blue = 0;
    pLayerCfg.Backcolor.Green = 0;
    pLayerCfg.Backcolor.Red = 0;
    
    if (HAL_LTDC_ConfigLayer(&hltdc, &pLayerCfg, 0) != HAL_OK) {
        Error_Handler();
    }
}

/**
  * @brief  Configure DMA2D for hardware acceleration
  * @retval None
  */
static void display_driver_dma2d_config(void)
{
    hdma2d.Instance = DMA2D;
    hdma2d.Init.Mode = DMA2D_M2M;
    hdma2d.Init.ColorMode = DMA2D_OUTPUT_RGB565;
    hdma2d.Init.OutputOffset = 0;
    
    hdma2d.LayerCfg[1].InputOffset = 0;
    hdma2d.LayerCfg[1].InputColorMode = DMA2D_INPUT_RGB565;
    hdma2d.LayerCfg[1].AlphaMode = DMA2D_NO_MODIF_ALPHA;
    hdma2d.LayerCfg[1].InputAlpha = 0;
    
    if (HAL_DMA2D_Init(&hdma2d) != HAL_OK) {
        Error_Handler();
    }
    
    if (HAL_DMA2D_ConfigLayer(&hdma2d, 1) != HAL_OK) {
        Error_Handler();
    }
}

/**
  * @brief  Clear display with specified color
  * @param  color: Color to fill (RGB565 format)
  * @retval None
  */
void display_driver_clear(uint16_t color)
{
    if (!display_config.is_initialized) return;
    
    /* Use DMA2D for fast clearing */
    if (HAL_DMA2D_Start(&hdma2d, color, FRAMEBUFFER_ADDRESS, DISPLAY_WIDTH, DISPLAY_HEIGHT) == HAL_OK) {
        HAL_DMA2D_PollForTransfer(&hdma2d, 100);
    } else {
        /* Fallback to CPU clear */
        uint32_t total_pixels = DISPLAY_WIDTH * DISPLAY_HEIGHT;
        for (uint32_t i = 0; i < total_pixels; i++) {
            framebuffer[i] = color;
        }
    }
}

/**
  * @brief  Fill rectangle with specified color
  * @param  x: X coordinate
  * @param  y: Y coordinate
  * @param  width: Rectangle width
  * @param  height: Rectangle height
  * @param  color: Fill color (RGB565 format)
  * @retval None
  */
void display_driver_fill_rect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color)
{
    if (!display_config.is_initialized) return;
    
    /* Boundary check */
    if (x >= DISPLAY_WIDTH || y >= DISPLAY_HEIGHT) return;
    if (x + width > DISPLAY_WIDTH) width = DISPLAY_WIDTH - x;
    if (y + height > DISPLAY_HEIGHT) height = DISPLAY_HEIGHT - y;
    
    /* Use DMA2D for hardware acceleration */
    uint32_t destination = FRAMEBUFFER_ADDRESS + (y * DISPLAY_WIDTH + x) * sizeof(uint16_t);
    
    hdma2d.Init.Mode = DMA2D_R2M;
    hdma2d.Init.ColorMode = DMA2D_OUTPUT_RGB565;
    hdma2d.Init.OutputOffset = DISPLAY_WIDTH - width;
    
    if (HAL_DMA2D_Init(&hdma2d) == HAL_OK) {
        if (HAL_DMA2D_Start(&hdma2d, color, destination, width, height) == HAL_OK) {
            HAL_DMA2D_PollForTransfer(&hdma2d, 100);
            return;
        }
    }
    
    /* Fallback to CPU rendering */
    for (uint16_t row = 0; row < height; row++) {
        uint16_t *line = &framebuffer[(y + row) * DISPLAY_WIDTH + x];
        for (uint16_t col = 0; col < width; col++) {
            line[col] = color;
        }
    }
}

/**
  * @brief  Draw single pixel
  * @param  x: X coordinate
  * @param  y: Y coordinate
  * @param  color: Pixel color (RGB565 format)
  * @retval None
  */
void display_driver_draw_pixel(uint16_t x, uint16_t y, uint16_t color)
{
    if (!display_config.is_initialized) return;
    if (x >= DISPLAY_WIDTH || y >= DISPLAY_HEIGHT) return;
    
    framebuffer[y * DISPLAY_WIDTH + x] = color;
}

/**
  * @brief  Get pixel color
  * @param  x: X coordinate
  * @param  y: Y coordinate
  * @retval Pixel color (RGB565 format)
  */
uint16_t display_driver_get_pixel(uint16_t x, uint16_t y)
{
    if (!display_config.is_initialized) return 0;
    if (x >= DISPLAY_WIDTH || y >= DISPLAY_HEIGHT) return 0;
    
    return framebuffer[y * DISPLAY_WIDTH + x];
}

/**
  * @brief  Set display brightness
  * @param  brightness: Brightness level (0-100)
  * @retval None
  */
void display_driver_set_brightness(uint8_t brightness)
{
    if (brightness > 100) brightness = 100;
    
    display_config.brightness = brightness;
    
    /* Set LTDC layer alpha based on brightness */
    uint8_t alpha = (brightness * 255) / 100;
    
    LTDC_LayerCfgTypeDef pLayerCfg;
    HAL_LTDC_GetConfigLayer(&hltdc, &pLayerCfg, 0);
    pLayerCfg.Alpha = alpha;
    HAL_LTDC_ConfigLayer(&hltdc, &pLayerCfg, 0);
}

/**
  * @brief  Get current brightness
  * @retval Current brightness level
  */
uint8_t display_driver_get_brightness(void)
{
    return display_config.brightness;
}

/**
  * @brief  Turn display on
  * @retval None
  */
void display_driver_on(void)
{
    HAL_LTDC_SetAlpha(&hltdc, display_config.brightness * 255 / 100, 0);
}

/**
  * @brief  Turn display off
  * @retval None
  */
void display_driver_off(void)
{
    HAL_LTDC_SetAlpha(&hltdc, 0, 0);
}

/**
  * @brief  LVGL flush callback
  * @param  disp_drv: Display driver
  * @param  area: Area to flush
  * @param  color_p: Color data
  * @retval None
  */
void display_driver_flush_cb(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p)
{
    if (!display_config.is_initialized) {
        lv_disp_flush_ready(disp_drv);
        return;
    }
    
    /* Calculate area parameters */
    uint32_t width = area->x2 - area->x1 + 1;
    uint32_t height = area->y2 - area->y1 + 1;
    uint32_t dest_addr = FRAMEBUFFER_ADDRESS + 
                        (area->y1 * DISPLAY_WIDTH + area->x1) * sizeof(uint16_t);
    
    /* Use DMA2D for copying if available */
    hdma2d.Init.Mode = DMA2D_M2M;
    hdma2d.Init.ColorMode = DMA2D_OUTPUT_RGB565;
    hdma2d.Init.OutputOffset = DISPLAY_WIDTH - width;
    
    hdma2d.LayerCfg[1].InputOffset = 0;
    hdma2d.LayerCfg[1].InputColorMode = DMA2D_INPUT_RGB565;
    
    if (HAL_DMA2D_Init(&hdma2d) == HAL_OK) {
        if (HAL_DMA2D_ConfigLayer(&hdma2d, 1) == HAL_OK) {
            if (HAL_DMA2D_Start(&hdma2d, (uint32_t)color_p, dest_addr, width, height) == HAL_OK) {
                HAL_DMA2D_PollForTransfer(&hdma2d, 100);
            }
        }
    } else {
        /* Fallback to CPU copy */
        for (uint32_t y = 0; y < height; y++) {
            uint16_t *dest_line = &framebuffer[(area->y1 + y) * DISPLAY_WIDTH + area->x1];
            lv_color_t *src_line = &color_p[y * width];
            
            for (uint32_t x = 0; x < width; x++) {
                dest_line[x] = src_line[x].full;
            }
        }
    }
    
    /* Clean data cache to ensure coherency */
    SCB_CleanDCache_by_Addr((uint32_t*)dest_addr, width * height * sizeof(uint16_t));
    
    lv_disp_flush_ready(disp_drv);
}

/**
  * @brief  LVGL wait callback
  * @param  disp_drv: Display driver
  * @retval None
  */
void display_driver_wait_cb(lv_disp_drv_t *disp_drv)
{
    /* Wait for DMA2D transfer complete if needed */
    while (HAL_DMA2D_GetState(&hdma2d) != HAL_DMA2D_STATE_READY) {
        osDelay(1);
    }
}

/**
  * @brief  Get framebuffer pointer
  * @retval Framebuffer pointer
  */
uint16_t* display_driver_get_framebuffer(void)
{
    return framebuffer;
}

/**
  * @brief  Swap framebuffers (double buffering)
  * @retval None
  */
void display_driver_swap_buffers(void)
{
    /* For single buffer implementation, this is a no-op */
    /* In double buffer implementation, this would swap active buffer */
}

/**
  * @brief  Check if display driver is initialized
  * @retval Initialization status
  */
bool display_driver_is_initialized(void)
{
    return display_config.is_initialized;
}

/**
  * @brief  Get display configuration
  * @retval Display configuration pointer
  */
display_config_t* display_driver_get_config(void)
{
    return &display_config;
}