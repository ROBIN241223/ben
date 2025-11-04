/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"

/* Private includes ----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/
/* GUI Event structure */
typedef enum {
  GUI_EVENT_NONE = 0,
  GUI_EVENT_SENSOR_UPDATE,
  GUI_EVENT_SYSTEM_UPDATE,
  GUI_EVENT_USER_INPUT,
  GUI_EVENT_SCREEN_CHANGE,
  GUI_EVENT_ERROR
} gui_event_type_t;

typedef struct {
  gui_event_type_t type;
  uint32_t data;
  uint32_t timestamp;
  char message[32];
} gui_event_t;

/* Sensor data structure */
typedef struct {
  float temperature;
  float humidity;
  float pressure;
  uint32_t timestamp;
} sensor_data_t;

/* Exported constants --------------------------------------------------------*/

/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* Private defines -----------------------------------------------------------*/
#define B1_Pin GPIO_PIN_13
#define B1_GPIO_Port GPIOC
#define LD1_Pin GPIO_PIN_0
#define LD1_GPIO_Port GPIOB
#define LD3_Pin GPIO_PIN_14
#define LD3_GPIO_Port GPIOB
#define STLINK_RX_Pin GPIO_PIN_8
#define STLINK_RX_GPIO_Port GPIOD
#define STLINK_TX_Pin GPIO_PIN_9
#define STLINK_TX_GPIO_Port GPIOD
#define USB_OTG_FS_PWR_EN_Pin GPIO_PIN_10
#define USB_OTG_FS_PWR_EN_GPIO_Port GPIOD
#define USB_OTG_FS_OVCR_Pin GPIO_PIN_7
#define USB_OTG_FS_OVCR_GPIO_Port GPIOG
#define LD2_Pin GPIO_PIN_1
#define LD2_GPIO_Port GPIOE

/* FreeRTOS objects */
extern osThreadId_t mainTaskHandle;
extern osThreadId_t guiTaskHandle;
extern osThreadId_t sensorTaskHandle;
extern osThreadId_t systemTaskHandle;

extern osMessageQueueId_t guiEventQueue;
extern osMessageQueueId_t sensorDataQueue;

extern osSemaphoreId_t displaySemaphore;
extern osSemaphoreId_t i2cMutex;

/* Hardware handles */
extern UART_HandleTypeDef huart3;
extern DMA2D_HandleTypeDef hdma2d;
extern LTDC_HandleTypeDef hltdc;
extern SDRAM_HandleTypeDef hsdram1;

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */