/**
 * @file motors.h
 * @brief Motor control interface for TB6612FNG motor driver
 * @author Your Name
 * @date October 25, 2025
 * 
 * Controls two DC motors with PWM speed control
 */

#ifndef MOTORS_H
#define MOTORS_H

#include <stdint.h>
#include <avr/io.h>

/**
 * @brief Motor direction enumeration
 */
typedef enum {
    MOTOR_FORWARD,
    MOTOR_BACKWARD,
    MOTOR_BRAKE,
    MOTOR_STOP
} motor_direction_t;

/**
 * @brief Initialize motor driver pins and PWM
 */
void motors_init(void);

/**
 * @brief Set speed and direction for both motors
 * @param left_speed Speed for left motor (0-255)
 * @param right_speed Speed for right motor (0-255)
 */
void motors_set_speed(uint8_t left_speed, uint8_t right_speed);

/**
 * @brief Set individual motor direction and speed
 * @param motor 0 for left motor (A), 1 for right motor (B)
 * @param direction Motor direction
 * @param speed Motor speed (0-255)
 */
void motor_set(uint8_t motor, motor_direction_t direction, uint8_t speed);

/**
 * @brief Stop both motors
 */
void motors_stop(void);

/**
 * @brief Brake both motors (active braking)
 */
void motors_brake(void);

/**
 * @brief Enable motor driver (STBY pin HIGH)
 */
void motors_enable(void);

/**
 * @brief Disable motor driver (STBY pin LOW)
 */
void motors_disable(void);

/**
 * @brief Move forward at specified speed
 * @param speed Speed (0-255)
 */
void motors_forward(uint8_t speed);

/**
 * @brief Move backward at specified speed
 * @param speed Speed (0-255)
 */
void motors_backward(uint8_t speed);

/**
 * @brief Turn left (right motor faster)
 * @param speed Base speed (0-255)
 * @param turn_rate Turn rate adjustment (0-255)
 */
void motors_turn_left(uint8_t speed, uint8_t turn_rate);

/**
 * @brief Turn right (left motor faster)
 * @param speed Base speed (0-255)
 * @param turn_rate Turn rate adjustment (0-255)
 */
void motors_turn_right(uint8_t speed, uint8_t turn_rate);

#endif // MOTORS_H
