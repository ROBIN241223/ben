#include <iostream>
#include <pthread.h>
#include <sched.h>
#include <unistd.h>
#include <signal.h>
#include <sys/mman.h>
#include <time.h>
#include <errno.h>
#include <string.h>

#include "main_window_rt.h"
#include "rt_task_manager.h"
#include "sensor_interface.h"
#include "system_monitor.h"

// Global application state
static bool application_running = true;

// Signal handler for graceful shutdown
void signal_handler(int sig) {
    std::cout << "\nReceived signal " << sig << ", shutting down gracefully..." << std::endl;
    application_running = false;
}

// Setup real-time scheduling
int setup_realtime_scheduling() {
    // Lock memory to prevent paging
    if (mlockall(MCL_CURRENT | MCL_FUTURE) != 0) {
        perror("mlockall failed");
        return -1;
    }
    
    // Set real-time priority for main thread
    struct sched_param param;
    param.sched_priority = 50; // Medium priority
    
    if (pthread_setschedparam(pthread_self(), SCHED_FIFO, &param) != 0) {
        perror("pthread_setschedparam failed");
        return -1;
    }
    
    std::cout << "Real-time scheduling configured successfully" << std::endl;
    return 0;
}

int main(int argc, char *argv[]) {
    std::cout << "Starting Untitled1 Embedded RT Application" << std::endl;
    
    // Setup signal handlers
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    // Setup real-time scheduling
    if (setup_realtime_scheduling() != 0) {
        std::cerr << "Warning: Failed to setup real-time scheduling" << std::endl;
        std::cerr << "Application will run with normal scheduling" << std::endl;
    }
    
    // Initialize components
    if (sensor_interface_init() != 0) {
        std::cerr << "Failed to initialize sensor interface" << std::endl;
        return -1;
    }
    
    if (system_monitor_init() != 0) {
        std::cerr << "Failed to initialize system monitor" << std::endl;
        return -1;
    }
    
    // Initialize GUI
    if (main_window_rt_init(argc, argv) != 0) {
        std::cerr << "Failed to initialize main window" << std::endl;
        return -1;
    }
    
    // Start real-time task manager
    RTTaskManager task_manager;
    if (task_manager.initialize() != 0) {
        std::cerr << "Failed to initialize task manager" << std::endl;
        return -1;
    }
    
    std::cout << "All components initialized successfully" << std::endl;
    
    // Main application loop
    while (application_running) {
        // Update system status
        system_monitor_update();
        
        // Process GUI events (non-blocking)
        main_window_rt_update();
        
        // Small delay to prevent excessive CPU usage
        usleep(10000); // 10ms
    }
    
    std::cout << "Shutting down application..." << std::endl;
    
    // Cleanup
    task_manager.cleanup();
    main_window_rt_cleanup();
    system_monitor_cleanup();
    sensor_interface_cleanup();
    
    // Unlock memory
    munlockall();
    
    std::cout << "Application shutdown complete" << std::endl;
    return 0;
}