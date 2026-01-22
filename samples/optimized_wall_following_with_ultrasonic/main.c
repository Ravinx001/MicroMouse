/**
 * @file main.c
 * @brief Optimized Wall Following with PID Control
 * @author MicroMouse Team
 * @date October 25, 2025
 * 
 * Advanced wall following algorithm with smooth PID control
 * Uses all available sensor data for optimal corridor navigation
 * Target: ATmega328P (Arduino Nano compatible)
 */

#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/wdt.h>

#include "config.h"
#include "uart.h"
#include "utils.h"
#include "sensors.h"
#include "motors.h"

// Global sensor data
sensor_data_t sensor_data;

// PID Controller Structure
typedef struct {
    float kp;           // Proportional gain
    float ki;           // Integral gain
    float kd;           // Derivative gain
    float error;        // Current error
    float last_error;   // Previous error
    float integral;     // Accumulated error
    float derivative;   // Rate of change
    float output;       // PID output
    uint32_t last_time; // Last update time
} pid_controller_t;

// Wall following state
typedef enum {
    STATE_BOTH_WALLS,      // Following both walls (centered)
    STATE_LEFT_WALL,       // Following left wall only
    STATE_RIGHT_WALL,      // Following right wall only
    STATE_NO_WALLS,        // No walls detected (straight)
    STATE_FRONT_WALL,      // Front wall detected (stop)
    STATE_STOPPED          // Stopped state
} wall_follow_state_t;

// Initialize PID controller with optimized values
pid_controller_t pid = {
    .kp = 1.5,          // Proportional: REDUCED for gentler correction (was 2.5)
    .ki = 0.05,         // Integral: slow drift correction
    .kd = 0.8,          // Derivative: REDUCED for smoother response (was 1.2)
    .error = 0.0,
    .last_error = 0.0,
    .integral = 0.0,
    .derivative = 0.0,
    .output = 0.0,
    .last_time = 0
};

// Current state
wall_follow_state_t current_state = STATE_NO_WALLS;

// Performance tuning parameters
#define MAX_CORRECTION 30           // Maximum speed correction (REDUCED from 45)
#define INTEGRAL_LIMIT 80.0         // Anti-windup limit
#define DERIVATIVE_FILTER 0.7       // Low-pass filter for derivative (0-1)
#define CONTROL_FREQUENCY_HZ 25     // Control loop frequency
#define CONTROL_PERIOD_MS (1000 / CONTROL_FREQUENCY_HZ)

// Smoothing filter for sensor readings
typedef struct {
    float prev_value;
    float alpha;        // Filter coefficient (0-1, higher = less filtering)
} low_pass_filter_t;

low_pass_filter_t left_filter = {0.0, 0.6};
low_pass_filter_t right_filter = {0.0, 0.6};
low_pass_filter_t front_filter = {0.0, 0.6};

/**
 * @brief Apply low-pass filter to smooth sensor readings
 */
float apply_filter(low_pass_filter_t *filter, float new_value) {
    filter->prev_value = (filter->alpha * new_value) + 
                         ((1.0 - filter->alpha) * filter->prev_value);
    return filter->prev_value;
}

/**
 * @brief Initialize all hardware peripherals
 */
void system_init(void) {
    wdt_disable();
    uart_init(BAUD_RATE);
    timer_init();
    sensors_init();
    motors_init();
    sei();
    
    // Enable motors
    motors_enable();
}

/**
 * @brief Calculate PID correction with improved algorithm
 * @param error Current position error
 * @return PID correction value
 */
float pid_calculate(float error) {
    // Calculate time delta (for derivative calculation)
    uint32_t current_time = millis();
    float dt = (float)(current_time - pid.last_time) / 1000.0;
    if (dt < 0.001) dt = 0.001;  // Prevent division by zero
    pid.last_time = current_time;
    
    // Update error
    pid.error = error;
    
    // Proportional term
    float p_term = pid.kp * pid.error;
    
    // Integral term with anti-windup
    pid.integral += pid.error * dt;
    if (pid.integral > INTEGRAL_LIMIT) pid.integral = INTEGRAL_LIMIT;
    if (pid.integral < -INTEGRAL_LIMIT) pid.integral = -INTEGRAL_LIMIT;
    float i_term = pid.ki * pid.integral;
    
    // Derivative term with filtering to reduce noise
    float derivative_raw = (pid.error - pid.last_error) / dt;
    pid.derivative = (DERIVATIVE_FILTER * derivative_raw) + 
                     ((1.0 - DERIVATIVE_FILTER) * pid.derivative);
    float d_term = pid.kd * pid.derivative;
    
    // Calculate total output
    pid.output = p_term + i_term + d_term;
    
    // Constrain output
    if (pid.output > MAX_CORRECTION) pid.output = MAX_CORRECTION;
    if (pid.output < -MAX_CORRECTION) pid.output = -MAX_CORRECTION;
    
    // Save for next iteration
    pid.last_error = pid.error;
    
    return pid.output;
}

/**
 * @brief Determine current wall following state
 */
wall_follow_state_t determine_state(void) {
    uint8_t left_valid = (sensor_data.left_distance >= MIN_WALL_DISTANCE && 
                          sensor_data.left_distance <= MAX_WALL_DISTANCE);
    uint8_t right_valid = (sensor_data.right_distance >= MIN_WALL_DISTANCE && 
                           sensor_data.right_distance <= MAX_WALL_DISTANCE);
    uint8_t front_close = (sensor_data.front_distance < FRONT_STOP_DISTANCE);
    
    if (front_close) {
        return STATE_FRONT_WALL;
    } else if (left_valid && right_valid) {
        return STATE_BOTH_WALLS;
    } else if (left_valid) {
        return STATE_LEFT_WALL;
    } else if (right_valid) {
        return STATE_RIGHT_WALL;
    } else {
        return STATE_NO_WALLS;
    }
}

/**
 * @brief Execute wall following control
 */
void wall_follow_control(void) {
    int16_t left_speed, right_speed;
    float correction = 0.0;
    float error = 0.0;
    
    // Read and filter sensors
    sensors_read_all(&sensor_data);
    float left_dist = apply_filter(&left_filter, (float)sensor_data.left_distance);
    float right_dist = apply_filter(&right_filter, (float)sensor_data.right_distance);
    float front_dist = apply_filter(&front_filter, (float)sensor_data.front_distance);
    
    // Determine state
    current_state = determine_state();
    
    switch (current_state) {
        case STATE_BOTH_WALLS:
            // Center between both walls
            error = left_dist - right_dist;
            correction = pid_calculate(error);
            
            left_speed = BASE_SPEED + (int16_t)correction;
            right_speed = BASE_SPEED - (int16_t)correction;
            
            uart_print("BOTH | L:");
            uart_print_int((uint16_t)left_dist);
            uart_print(" R:");
            uart_print_int((uint16_t)right_dist);
            uart_print(" E:");
            uart_print_float(error, 1);
            uart_print(" C:");
            uart_print_float(correction, 1);
            uart_println("");
            break;
            
        case STATE_LEFT_WALL:
            // Follow left wall at target distance
            error = left_dist - TARGET_WALL_DISTANCE;
            correction = pid_calculate(error);
            
            left_speed = BASE_SPEED + (int16_t)correction;
            right_speed = BASE_SPEED - (int16_t)correction;
            
            uart_print("LEFT | L:");
            uart_print_int((uint16_t)left_dist);
            uart_print(" E:");
            uart_print_float(error, 1);
            uart_print(" C:");
            uart_print_float(correction, 1);
            uart_println("");
            break;
            
        case STATE_RIGHT_WALL:
            // Follow right wall at target distance
            error = TARGET_WALL_DISTANCE - right_dist;
            correction = pid_calculate(error);
            
            left_speed = BASE_SPEED + (int16_t)correction;
            right_speed = BASE_SPEED - (int16_t)correction;
            
            uart_print("RIGHT | R:");
            uart_print_int((uint16_t)right_dist);
            uart_print(" E:");
            uart_print_float(error, 1);
            uart_print(" C:");
            uart_print_float(correction, 1);
            uart_println("");
            break;
            
        case STATE_NO_WALLS:
            // No walls - drive straight, reset integral
            left_speed = BASE_SPEED;
            right_speed = BASE_SPEED;
            pid.integral = 0.0;
            pid.last_error = 0.0;
            
            uart_println("NO WALLS - Straight");
            break;
            
        case STATE_FRONT_WALL:
            // Front wall detected - stop
            motors_stop();
            uart_print("FRONT WALL DETECTED! Distance: ");
            uart_print_int((uint16_t)front_dist);
            uart_println("cm - STOPPED");
            delay_ms(2000);
            return;
            
        default:
            left_speed = 0;
            right_speed = 0;
            break;
    }
    
    // Constrain motor speeds
    if (left_speed < 0) left_speed = 0;
    if (left_speed > 255) left_speed = 255;
    if (right_speed < 0) right_speed = 0;
    if (right_speed > 255) right_speed = 255;
    
    // Apply speeds
    motors_set_speed((uint8_t)left_speed, (uint8_t)right_speed);
}

/**
 * @brief Main program - Optimized wall following
 */
int main(void) {
    // Initialize hardware
    system_init();
    
    // Startup banner
    uart_println("");
    uart_println("==========================================");
    uart_println("  MicroMouse - Optimized Wall Following");
    uart_println("  PID Control with State Machine");
    uart_println("==========================================");
    uart_println("");
    uart_print("Base Speed: ");
    uart_print_int(BASE_SPEED);
    uart_println("");
    uart_print("Target Distance: ");
    uart_print_float(TARGET_WALL_DISTANCE, 1);
    uart_println(" cm");
    uart_print("PID Gains - Kp:");
    uart_print_float(pid.kp, 2);
    uart_print(" Ki:");
    uart_print_float(pid.ki, 3);
    uart_print(" Kd:");
    uart_print_float(pid.kd, 2);
    uart_println("");
    uart_print("Control Freq: ");
    uart_print_int(CONTROL_FREQUENCY_HZ);
    uart_println(" Hz");
    uart_println("==========================================");
    uart_println("");
    
    // Countdown
    uart_println("Starting in 3 seconds...");
    delay_ms(1000);
    uart_println("3...");
    delay_ms(1000);
    uart_println("2...");
    delay_ms(1000);
    uart_println("1...");
    delay_ms(1000);
    uart_println("GO!");
    uart_println("");
    
    // Initialize PID timer
    pid.last_time = millis();
    
    // Main control loop
    while (1) {
        // Execute wall following
        wall_follow_control();
        
        // Maintain consistent control frequency
        delay_ms(CONTROL_PERIOD_MS);
    }
    
    return 0;
}
