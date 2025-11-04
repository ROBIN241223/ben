#include "rt_task_manager.h"
#include <iostream>
#include <sched.h>
#include <unistd.h>
#include <cstring>
#include <algorithm>

RTTaskManager::RTTaskManager() {
    pthread_mutex_init(&task_mutex, nullptr);
}

RTTaskManager::~RTTaskManager() {
    cleanup();
    pthread_mutex_destroy(&task_mutex);
}

int RTTaskManager::initialize() {
    std::cout << "Initializing RT Task Manager" << std::endl;
    
    // Add default tasks
    add_task(RTTaskType::SENSOR_READER, RTTaskPriority::HIGH, sensor_reader_task);
    add_task(RTTaskType::DATA_PROCESSOR, RTTaskPriority::MEDIUM, data_processor_task);
    add_task(RTTaskType::UI_UPDATER, RTTaskPriority::LOW, ui_updater_task);
    add_task(RTTaskType::SYSTEM_MONITOR, RTTaskPriority::MEDIUM, system_monitor_task);
    
    // Start all tasks
    for (auto& task : tasks) {
        start_task(task->type);
    }
    
    std::cout << "RT Task Manager initialized with " << tasks.size() << " tasks" << std::endl;
    return 0;
}

int RTTaskManager::cleanup() {
    std::cout << "Cleaning up RT Task Manager" << std::endl;
    
    stop_all_tasks();
    
    pthread_mutex_lock(&task_mutex);
    tasks.clear();
    pthread_mutex_unlock(&task_mutex);
    
    return 0;
}

int RTTaskManager::add_task(RTTaskType type, RTTaskPriority priority, void* (*task_function)(void*), void* data) {
    pthread_mutex_lock(&task_mutex);
    
    // Check if task already exists
    if (find_task(type) != nullptr) {
        pthread_mutex_unlock(&task_mutex);
        std::cerr << "Task type already exists" << std::endl;
        return -1;
    }
    
    auto task = std::make_unique<RTTask>(type, priority, task_function, data);
    tasks.push_back(std::move(task));
    
    pthread_mutex_unlock(&task_mutex);
    
    std::cout << "Added task type " << static_cast<int>(type) << " with priority " << static_cast<int>(priority) << std::endl;
    return 0;
}

int RTTaskManager::start_task(RTTaskType type) {
    pthread_mutex_lock(&task_mutex);
    
    RTTask* task = find_task(type);
    if (task == nullptr) {
        pthread_mutex_unlock(&task_mutex);
        std::cerr << "Task type not found" << std::endl;
        return -1;
    }
    
    if (task->running) {
        pthread_mutex_unlock(&task_mutex);
        std::cout << "Task already running" << std::endl;
        return 0;
    }
    
    // Setup thread attributes
    pthread_attr_t attr;
    if (setup_thread_attributes(&attr, task->priority) != 0) {
        pthread_mutex_unlock(&task_mutex);
        return -1;
    }
    
    // Create thread
    if (pthread_create(&task->thread, &attr, task->task_function, task->task_data) != 0) {
        pthread_attr_destroy(&attr);
        pthread_mutex_unlock(&task_mutex);
        std::cerr << "Failed to create thread for task" << std::endl;
        return -1;
    }
    
    task->running = true;
    pthread_attr_destroy(&attr);
    pthread_mutex_unlock(&task_mutex);
    
    std::cout << "Started task type " << static_cast<int>(type) << std::endl;
    return 0;
}

int RTTaskManager::stop_task(RTTaskType type) {
    pthread_mutex_lock(&task_mutex);
    
    RTTask* task = find_task(type);
    if (task == nullptr || !task->running) {
        pthread_mutex_unlock(&task_mutex);
        return -1;
    }
    
    task->running = false;
    
    // Cancel thread
    pthread_cancel(task->thread);
    pthread_join(task->thread, nullptr);
    
    pthread_mutex_unlock(&task_mutex);
    
    std::cout << "Stopped task type " << static_cast<int>(type) << std::endl;
    return 0;
}

int RTTaskManager::stop_all_tasks() {
    std::cout << "Stopping all tasks" << std::endl;
    
    pthread_mutex_lock(&task_mutex);
    
    for (auto& task : tasks) {
        if (task->running) {
            task->running = false;
            pthread_cancel(task->thread);
            pthread_join(task->thread, nullptr);
        }
    }
    
    pthread_mutex_unlock(&task_mutex);
    
    std::cout << "All tasks stopped" << std::endl;
    return 0;
}

void RTTaskManager::print_task_status() {
    pthread_mutex_lock(&task_mutex);
    
    std::cout << "=== Task Status ===" << std::endl;
    for (const auto& task : tasks) {
        std::cout << "Task " << static_cast<int>(task->type) 
                  << " Priority: " << static_cast<int>(task->priority)
                  << " Running: " << (task->running ? "Yes" : "No") << std::endl;
    }
    std::cout << "==================" << std::endl;
    
    pthread_mutex_unlock(&task_mutex);
}

int RTTaskManager::setup_thread_attributes(pthread_attr_t* attr, RTTaskPriority priority) {
    if (pthread_attr_init(attr) != 0) {
        std::cerr << "Failed to initialize thread attributes" << std::endl;
        return -1;
    }
    
    // Set scheduling policy
    if (pthread_attr_setschedpolicy(attr, SCHED_FIFO) != 0) {
        std::cerr << "Failed to set scheduling policy" << std::endl;
        pthread_attr_destroy(attr);
        return -1;
    }
    
    // Set priority
    struct sched_param param;
    param.sched_priority = static_cast<int>(priority);
    
    if (pthread_attr_setschedparam(attr, &param) != 0) {
        std::cerr << "Failed to set thread priority" << std::endl;
        pthread_attr_destroy(attr);
        return -1;
    }
    
    // Set inherit scheduler
    if (pthread_attr_setinheritsched(attr, PTHREAD_EXPLICIT_SCHED) != 0) {
        std::cerr << "Failed to set inherit scheduler" << std::endl;
        pthread_attr_destroy(attr);
        return -1;
    }
    
    return 0;
}

RTTask* RTTaskManager::find_task(RTTaskType type) {
    auto it = std::find_if(tasks.begin(), tasks.end(),
        [type](const std::unique_ptr<RTTask>& task) {
            return task->type == type;
        });
    
    return (it != tasks.end()) ? it->get() : nullptr;
}

// Task function implementations
void* sensor_reader_task(void* arg) {
    std::cout << "Sensor reader task started" << std::endl;
    
    while (true) {
        // Simulate sensor reading
        // In real implementation, read from actual sensors
        usleep(100000); // 100ms
        
        // Check for cancellation
        pthread_testcancel();
    }
    
    return nullptr;
}

void* data_processor_task(void* arg) {
    std::cout << "Data processor task started" << std::endl;
    
    while (true) {
        // Simulate data processing
        // In real implementation, process sensor data
        usleep(50000); // 50ms
        
        pthread_testcancel();
    }
    
    return nullptr;
}

void* ui_updater_task(void* arg) {
    std::cout << "UI updater task started" << std::endl;
    
    while (true) {
        // Simulate UI updates
        // In real implementation, update GUI components
        usleep(33000); // ~30 FPS
        
        pthread_testcancel();
    }
    
    return nullptr;
}

void* system_monitor_task(void* arg) {
    std::cout << "System monitor task started" << std::endl;
    
    while (true) {
        // Simulate system monitoring
        // In real implementation, monitor system resources
        usleep(1000000); // 1 second
        
        pthread_testcancel();
    }
    
    return nullptr;
}