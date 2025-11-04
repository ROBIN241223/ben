#ifndef SYSTEM_MONITOR_H
#define SYSTEM_MONITOR_H

#ifdef __cplusplus
extern "C" {
#endif

// System statistics structure
typedef struct {
    float cpu_usage;        // CPU usage percentage
    float memory_usage;     // Memory usage percentage
    unsigned long uptime;   // System uptime in seconds
    int active_tasks;       // Number of active tasks
    float temperature;      // System temperature (if available)
} system_stats_t;

// Monitor functions
int system_monitor_init(void);
void system_monitor_cleanup(void);
void system_monitor_update(void);
int system_monitor_get_stats(system_stats_t *stats);
void system_monitor_print_stats(void);

// Specific monitoring functions
float system_monitor_get_cpu_usage(void);
float system_monitor_get_memory_usage(void);
unsigned long system_monitor_get_uptime(void);
int system_monitor_get_task_count(void);

#ifdef __cplusplus
}
#endif

#endif // SYSTEM_MONITOR_H