#include "sensor_interface.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>

// Simulated sensor availability
static bool sensor_available[SENSOR_COUNT] = {true, true, false, true};

// Sensor names
static const char* sensor_names[SENSOR_COUNT] = {
    "Temperature",
    "Humidity", 
    "Pressure",
    "Light"
};

int sensor_interface_init(void) {
    std::cout << "Initializing sensor interface" << std::endl;
    
    // Initialize random seed for sensor simulation
    srand(time(nullptr));
    
    // Check sensor availability (simulated)
    for (int i = 0; i < SENSOR_COUNT; i++) {
        if (sensor_available[i]) {
            std::cout << "Sensor " << sensor_names[i] << " initialized successfully" << std::endl;
        } else {
            std::cout << "Sensor " << sensor_names[i] << " not available" << std::endl;
        }
    }
    
    return 0;
}

void sensor_interface_cleanup(void) {
    std::cout << "Cleaning up sensor interface" << std::endl;
    
    // Cleanup sensor resources
    for (int i = 0; i < SENSOR_COUNT; i++) {
        sensor_available[i] = false;
    }
}

int sensor_interface_read(sensor_type_t type, sensor_data_t *data) {
    if (data == nullptr || type >= SENSOR_COUNT) {
        return -1;
    }
    
    if (!sensor_available[type]) {
        data->valid = false;
        return -1;
    }
    
    // Simulate sensor reading
    data->type = type;
    data->timestamp = time(nullptr);
    data->valid = true;
    
    switch (type) {
        case SENSOR_TEMPERATURE:
            // Simulate temperature between 15-35°C
            data->value = 15.0f + (rand() % 2000) / 100.0f;
            break;
            
        case SENSOR_HUMIDITY:
            // Simulate humidity between 30-80%
            data->value = 30.0f + (rand() % 5000) / 100.0f;
            break;
            
        case SENSOR_PRESSURE:
            // Simulate pressure between 990-1030 hPa
            data->value = 990.0f + (rand() % 4000) / 100.0f;
            break;
            
        case SENSOR_LIGHT:
            // Simulate light between 0-100%
            data->value = (rand() % 10000) / 100.0f;
            break;
            
        default:
            data->valid = false;
            return -1;
    }
    
    return 0;
}

int sensor_interface_read_all(sensor_data_t *data_array, int max_count) {
    if (data_array == nullptr || max_count <= 0) {
        return -1;
    }
    
    int count = 0;
    int max_sensors = (max_count < SENSOR_COUNT) ? max_count : SENSOR_COUNT;
    
    for (int i = 0; i < max_sensors; i++) {
        if (sensor_interface_read(static_cast<sensor_type_t>(i), &data_array[count]) == 0) {
            count++;
        }
    }
    
    return count;
}

bool sensor_interface_is_available(sensor_type_t type) {
    if (type >= SENSOR_COUNT) {
        return false;
    }
    
    return sensor_available[type];
}

const char* sensor_interface_get_name(sensor_type_t type) {
    if (type >= SENSOR_COUNT) {
        return "Unknown";
    }
    
    return sensor_names[type];
}