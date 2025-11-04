#ifndef RT_TASK_MANAGER_H
#define RT_TASK_MANAGER_H

#include <pthread.h>
#include <vector>
#include <memory>

// Real-time task priorities
enum class RTTaskPriority {
    CRITICAL = 90,
    HIGH = 70,
    MEDIUM = 50,
    LOW = 30
};

// Task types
enum class RTTaskType {
    SENSOR_READER,
    DATA_PROCESSOR,
    UI_UPDATER,
    SYSTEM_MONITOR
};

// Real-time task structure
struct RTTask {
    pthread_t thread;
    RTTaskType type;
    RTTaskPriority priority;
    bool running;
    void* (*task_function)(void*);
    void* task_data;
    
    RTTask(RTTaskType t, RTTaskPriority p, void* (*func)(void*), void* data = nullptr)
        : type(t), priority(p), running(false), task_function(func), task_data(data) {}
};

class RTTaskManager {
public:
    RTTaskManager();
    ~RTTaskManager();
    
    int initialize();
    int cleanup();
    
    int add_task(RTTaskType type, RTTaskPriority priority, void* (*task_function)(void*), void* data = nullptr);
    int start_task(RTTaskType type);
    int stop_task(RTTaskType type);
    int stop_all_tasks();
    
    void print_task_status();
    
private:
    std::vector<std::unique_ptr<RTTask>> tasks;
    pthread_mutex_t task_mutex;
    
    int setup_thread_attributes(pthread_attr_t* attr, RTTaskPriority priority);
    RTTask* find_task(RTTaskType type);
};

// Task function prototypes
void* sensor_reader_task(void* arg);
void* data_processor_task(void* arg);
void* ui_updater_task(void* arg);
void* system_monitor_task(void* arg);

#endif // RT_TASK_MANAGER_H