#ifndef SENSOR_INTERFACE_H
#define SENSOR_INTERFACE_H

#ifdef __cplusplus
extern "C" {
#endif

// Sensor types
typedef enum {
    SENSOR_TEMPERATURE,
    SENSOR_HUMIDITY,
    SENSOR_PRESSURE,
    SENSOR_LIGHT,
    SENSOR_COUNT
} sensor_type_t;

// Sensor data structure
typedef struct {
    sensor_type_t type;
    float value;
    unsigned long timestamp;
    bool valid;
} sensor_data_t;

// Interface functions
int sensor_interface_init(void);
void sensor_interface_cleanup(void);
int sensor_interface_read(sensor_type_t type, sensor_data_t *data);
int sensor_interface_read_all(sensor_data_t *data_array, int max_count);
bool sensor_interface_is_available(sensor_type_t type);
const char* sensor_interface_get_name(sensor_type_t type);

#ifdef __cplusplus
}
#endif

#endif // SENSOR_INTERFACE_H