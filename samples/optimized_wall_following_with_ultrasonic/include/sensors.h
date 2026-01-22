/**
 * @file sensors.h
 * @brief Ultrasonic sensor interface (HC-SR04)
 * @author Your Name
 * @date October 25, 2025
 * 
 * Provides distance measurement using ultrasonic sensors
 */

#ifndef SENSORS_H
#define SENSORS_H

#include <stdint.h>
#include <avr/io.h>

/**
 * @brief Sensor position enumeration
 */
typedef enum {
    SENSOR_LEFT = 0,
    SENSOR_FRONT = 1,
    SENSOR_RIGHT = 2
} sensor_position_t;

/**
 * @brief Sensor reading structure
 */
typedef struct {
    uint16_t left_distance;   // Distance in cm
    uint16_t front_distance;  // Distance in cm
    uint16_t right_distance;  // Distance in cm
    uint8_t left_valid;       // 1 if reading valid, 0 if timeout
    uint8_t front_valid;      // 1 if reading valid, 0 if timeout
    uint8_t right_valid;      // 1 if reading valid, 0 if timeout
} sensor_data_t;

/**
 * @brief Initialize ultrasonic sensor pins
 */
void sensors_init(void);

/**
 * @brief Read distance from a specific sensor
 * @param sensor Sensor position (SENSOR_LEFT, SENSOR_FRONT, SENSOR_RIGHT)
 * @return Distance in centimeters (999 if no obstacle detected)
 */
uint16_t sensor_read_distance(sensor_position_t sensor);

/**
 * @brief Read all three sensors
 * @param data Pointer to sensor_data_t structure to store results
 */
void sensors_read_all(sensor_data_t *data);

/**
 * @brief Trigger ultrasonic pulse
 * @param trig_port Port register for trigger pin
 * @param trig_pin Pin number for trigger
 */
void sensor_trigger(volatile uint8_t *trig_port, uint8_t trig_pin);

/**
 * @brief Measure echo pulse duration
 * @param echo_pinreg PIN register for echo pin
 * @param echo_pin Pin number for echo
 * @param timeout Timeout in microseconds
 * @return Pulse duration in microseconds (0 if timeout)
 */
uint32_t sensor_pulse_in(volatile uint8_t *echo_pinreg, uint8_t echo_pin, uint32_t timeout);

/**
 * @brief Convert pulse duration to distance
 * @param duration Pulse duration in microseconds
 * @return Distance in centimeters
 */
uint16_t sensor_calculate_distance(uint32_t duration);

/**
 * @brief Print sensor readings to serial
 * @param data Pointer to sensor_data_t structure
 */
void sensors_print_data(const sensor_data_t *data);

#endif // SENSORS_H
