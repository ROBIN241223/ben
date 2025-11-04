#include "system_monitor.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include <sys/sysinfo.h>

static system_stats_t current_stats = {0};
static time_t monitor_start_time = 0;

int system_monitor_init(void) {
    std::cout << "Initializing system monitor" << std::endl;
    
    monitor_start_time = time(nullptr);
    
    // Initialize stats
    current_stats.cpu_usage = 0.0f;
    current_stats.memory_usage = 0.0f;
    current_stats.uptime = 0;
    current_stats.active_tasks = 0;
    current_stats.temperature = 0.0f;
    
    // Initial update
    system_monitor_update();
    
    std::cout << "System monitor initialized" << std::endl;
    return 0;
}

void system_monitor_cleanup(void) {
    std::cout << "Cleaning up system monitor" << std::endl;
    // No specific cleanup needed for this implementation
}

void system_monitor_update(void) {
    // Update CPU usage
    current_stats.cpu_usage = system_monitor_get_cpu_usage();
    
    // Update memory usage
    current_stats.memory_usage = system_monitor_get_memory_usage();
    
    // Update uptime
    current_stats.uptime = system_monitor_get_uptime();
    
    // Update task count
    current_stats.active_tasks = system_monitor_get_task_count();
    
    // Update temperature (simulated)
    current_stats.temperature = 45.0f + (rand() % 200) / 10.0f; // 45-65°C
}

int system_monitor_get_stats(system_stats_t *stats) {
    if (stats == nullptr) {
        return -1;
    }
    
    *stats = current_stats;
    return 0;
}

void system_monitor_print_stats(void) {
    std::cout << "=== System Statistics ===" << std::endl;
    std::cout << "CPU Usage: " << current_stats.cpu_usage << "%" << std::endl;
    std::cout << "Memory Usage: " << current_stats.memory_usage << "%" << std::endl;
    std::cout << "Uptime: " << current_stats.uptime << " seconds" << std::endl;
    std::cout << "Active Tasks: " << current_stats.active_tasks << std::endl;
    std::cout << "Temperature: " << current_stats.temperature << "°C" << std::endl;
    std::cout << "=========================" << std::endl;
}

float system_monitor_get_cpu_usage(void) {
    // Simplified CPU usage calculation
    // In a real implementation, you would read from /proc/stat
    static unsigned long last_idle = 0, last_total = 0;
    
    std::ifstream stat_file("/proc/stat");
    if (!stat_file.is_open()) {
        // Fallback: simulate CPU usage
        return 5.0f + (rand() % 300) / 10.0f; // 5-35%
    }
    
    std::string line;
    std::getline(stat_file, line);
    stat_file.close();
    
    std::istringstream iss(line);
    std::string cpu_label;
    unsigned long user, nice, system, idle, iowait, irq, softirq, steal;
    
    iss >> cpu_label >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal;
    
    unsigned long total = user + nice + system + idle + iowait + irq + softirq + steal;
    unsigned long diff_idle = idle - last_idle;
    unsigned long diff_total = total - last_total;
    
    float cpu_usage = 0.0f;
    if (diff_total > 0) {
        cpu_usage = 100.0f * (diff_total - diff_idle) / diff_total;
    }
    
    last_idle = idle;
    last_total = total;
    
    return cpu_usage;
}

float system_monitor_get_memory_usage(void) {
    struct sysinfo info;
    
    if (sysinfo(&info) != 0) {
        // Fallback: simulate memory usage
        return 25.0f + (rand() % 400) / 10.0f; // 25-65%
    }
    
    unsigned long total_ram = info.totalram * info.mem_unit;
    unsigned long free_ram = info.freeram * info.mem_unit;
    unsigned long used_ram = total_ram - free_ram;
    
    return (100.0f * used_ram) / total_ram;
}

unsigned long system_monitor_get_uptime(void) {
    struct sysinfo info;
    
    if (sysinfo(&info) != 0) {
        // Fallback: calculate from monitor start time
        return time(nullptr) - monitor_start_time;
    }
    
    return info.uptime;
}

int system_monitor_get_task_count(void) {
    struct sysinfo info;
    
    if (sysinfo(&info) != 0) {
        // Fallback: simulate task count
        return 150 + (rand() % 50); // 150-200 tasks
    }
    
    return info.procs;
}