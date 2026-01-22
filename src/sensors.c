/**
 * @file sensors.c
 * @brief Ultrasonic sensor implementation
 * @author Your Name
 * @date October 25, 2025
 */

#include "sensors.h"
#include "config.h"
#include "utils.h"
#include "uart.h"
#include <avr/io.h>
#include <util/delay.h>

void sensors_init(void) {
    // Configure TRIG pins as outputs
    LEFT_TRIG_DDR |= (1 << LEFT_TRIG_PIN);
    FRONT_TRIG_DDR |= (1 << FRONT_TRIG_PIN);
    RIGHT_TRIG_DDR |= (1 << RIGHT_TRIG_PIN);
    
    // Configure ECHO pins as inputs
    LEFT_ECHO_DDR &= ~(1 << LEFT_ECHO_PIN);
    FRONT_ECHO_DDR &= ~(1 << FRONT_ECHO_PIN);
    RIGHT_ECHO_DDR &= ~(1 << RIGHT_ECHO_PIN);
    
    // Initialize TRIG pins LOW
    LEFT_TRIG_PORT &= ~(1 << LEFT_TRIG_PIN);
    FRONT_TRIG_PORT &= ~(1 << FRONT_TRIG_PIN);
    RIGHT_TRIG_PORT &= ~(1 << RIGHT_TRIG_PIN);
}

void sensor_trigger(volatile uint8_t *trig_port, uint8_t trig_pin) {
    // Send 10us pulse
    *trig_port &= ~(1 << trig_pin);
    _delay_us(3);
    *trig_port |= (1 << trig_pin);
    _delay_us(10);
    *trig_port &= ~(1 << trig_pin);
}

uint32_t sensor_pulse_in(volatile uint8_t *echo_pinreg, uint8_t echo_pin, uint32_t timeout) {
    uint32_t start_time = micros();
    uint32_t pulse_start, pulse_end;
    
    // Wait for echo to go HIGH (start of pulse)
    while (!(*echo_pinreg & (1 << echo_pin))) {
        if ((micros() - start_time) > timeout) {
            return 0; // Timeout
        }
    }
    pulse_start = micros();
    
    // Wait for echo to go LOW (end of pulse)
    while (*echo_pinreg & (1 << echo_pin)) {
        if ((micros() - pulse_start) > timeout) {
            return 0; // Timeout
        }
    }
    pulse_end = micros();
    
    return pulse_end - pulse_start;
}

uint16_t sensor_calculate_distance(uint32_t duration) {
    if (duration == 0) {
        return NO_OBSTACLE_DISTANCE;
    }
    
    // Speed of sound = 343 m/s = 0.0343 cm/us
    // Distance = (duration * 0.0343) / 2
    // Using integer arithmetic: distance = (duration * 343) / 20000
    // Simplified: distance = (duration * 34) / 2000
    uint16_t distance = (duration * 34) / 2000;
    
    return distance;
}

uint16_t sensor_read_distance(sensor_position_t sensor) {
    uint32_t duration = 0;
    
    switch (sensor) {
        case SENSOR_LEFT:
            sensor_trigger(&LEFT_TRIG_PORT, LEFT_TRIG_PIN);
            duration = sensor_pulse_in(&LEFT_ECHO_PINREG, LEFT_ECHO_PIN, ULTRASONIC_TIMEOUT);
            break;
            
        case SENSOR_FRONT:
            sensor_trigger(&FRONT_TRIG_PORT, FRONT_TRIG_PIN);
            duration = sensor_pulse_in(&FRONT_ECHO_PINREG, FRONT_ECHO_PIN, ULTRASONIC_TIMEOUT);
            break;
            
        case SENSOR_RIGHT:
            sensor_trigger(&RIGHT_TRIG_PORT, RIGHT_TRIG_PIN);
            duration = sensor_pulse_in(&RIGHT_ECHO_PINREG, RIGHT_ECHO_PIN, ULTRASONIC_TIMEOUT);
            break;
            
        default:
            return NO_OBSTACLE_DISTANCE;
    }
    
    return sensor_calculate_distance(duration);
}

void sensors_read_all(sensor_data_t *data) {
    // Read left sensor
    data->left_distance = sensor_read_distance(SENSOR_LEFT);
    data->left_valid = (data->left_distance < NO_OBSTACLE_DISTANCE) ? 1 : 0;
    
    // Small delay between readings
    _delay_ms(10);
    
    // Read front sensor
    data->front_distance = sensor_read_distance(SENSOR_FRONT);
    data->front_valid = (data->front_distance < NO_OBSTACLE_DISTANCE) ? 1 : 0;
    
    _delay_ms(10);
    
    // Read right sensor
    data->right_distance = sensor_read_distance(SENSOR_RIGHT);
    data->right_valid = (data->right_distance < NO_OBSTACLE_DISTANCE) ? 1 : 0;
}

void sensors_print_data(const sensor_data_t *data) {
    uart_print("L: ");
    
    // Add spacing for alignment
    if (data->left_distance < 100) uart_print(" ");
    if (data->left_distance < 10) uart_print(" ");
    uart_print_uint(data->left_distance);
    uart_print("cm | F: ");
    
    if (data->front_distance < 100) uart_print(" ");
    if (data->front_distance < 10) uart_print(" ");
    uart_print_uint(data->front_distance);
    uart_print("cm | R: ");
    
    if (data->right_distance < 100) uart_print(" ");
    if (data->right_distance < 10) uart_print(" ");
    uart_print_uint(data->right_distance);
    uart_print("cm");
}
