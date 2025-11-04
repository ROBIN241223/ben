#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "main_window.h"

#ifdef __cplusplus
extern "C" {
#endif

// External task handles
extern TaskHandle_t main_task_handle;
extern TaskHandle_t ui_task_handle;
extern TaskHandle_t display_task_handle;

// External queues and semaphores
extern QueueHandle_t ui_event_queue;
extern SemaphoreHandle_t display_mutex;

// Task function declarations
void main_task(void *parameters);
void ui_task(void *parameters);
void display_task(void *parameters);

// Task management functions
void task_manager_suspend_all(void);
void task_manager_resume_all(void);
void task_manager_get_status(void);

#ifdef __cplusplus
}
#endif

#endif // TASK_MANAGER_H