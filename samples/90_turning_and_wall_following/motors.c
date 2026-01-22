/**
 * @file motors.c
 * @brief Motor control implementation for TB6612FNG motor driver
 * @author Your Name
 * @date October 25, 2025
 * 
 * Controls two DC motors with PWM speed control
 */

#include "motors.h"
#include "config.h"
#include <avr/io.h>
#include <util/delay.h>

/**
 * @brief Initialize motor driver pins and PWM
 */
void motors_init(void) {
    // Configure Motor A (Left) pins as outputs
    AIN1_DDR |= (1 << AIN1_PIN);
    AIN2_DDR |= (1 << AIN2_PIN);
    PWMA_DDR |= (1 << PWMA_PIN);
    
    // Configure Motor B (Right) pins as outputs
    BIN1_DDR |= (1 << BIN1_PIN);
    BIN2_DDR |= (1 << BIN2_PIN);
    PWMB_DDR |= (1 << PWMB_PIN);
    
    // Configure Standby pin as output
    STBY_DDR |= (1 << STBY_PIN);
    
    // Initialize all pins to LOW
    AIN1_PORT &= ~(1 << AIN1_PIN);
    AIN2_PORT &= ~(1 << AIN2_PIN);
    BIN1_PORT &= ~(1 << BIN1_PIN);
    BIN2_PORT &= ~(1 << BIN2_PIN);
    
    // Setup PWM for Motor A (Timer0, Channel B - OC0B on PD5)
    TCCR0A |= (1 << COM0B1) | (1 << WGM00) | (1 << WGM01);  // Fast PWM, non-inverting mode
    TCCR0B |= (1 << CS01);  // Prescaler 8
    OCR0B = 0;  // Initial speed 0
    
    // Setup PWM for Motor B (Timer2, Channel B - OC2B on PD3)
    TCCR2A |= (1 << COM2B1) | (1 << WGM20) | (1 << WGM21);  // Fast PWM, non-inverting mode
    TCCR2B |= (1 << CS21);  // Prescaler 8
    OCR2B = 0;  // Initial speed 0
}

/**
 * @brief Set speed and direction for both motors
 * @param left_speed Speed for left motor (0-255)
 * @param right_speed Speed for right motor (0-255)
 */
void motors_set_speed(uint8_t left_speed, uint8_t right_speed) {
    // Set Motor A (Left) forward
    AIN1_PORT |= (1 << AIN1_PIN);
    AIN2_PORT &= ~(1 << AIN2_PIN);
    OCR0B = left_speed;
    
    // Set Motor B (Right) forward
    BIN1_PORT |= (1 << BIN1_PIN);
    BIN2_PORT &= ~(1 << BIN2_PIN);
    OCR2B = right_speed;
}

/**
 * @brief Set individual motor direction and speed
 * @param motor 0 for left motor (A), 1 for right motor (B)
 * @param direction Motor direction
 * @param speed Motor speed (0-255)
 */
void motor_set(uint8_t motor, motor_direction_t direction, uint8_t speed) {
    if (motor == 0) {  // Left Motor (A)
        switch (direction) {
            case MOTOR_FORWARD:
                AIN1_PORT |= (1 << AIN1_PIN);
                AIN2_PORT &= ~(1 << AIN2_PIN);
                OCR0B = speed;
                break;
            case MOTOR_BACKWARD:
                AIN1_PORT &= ~(1 << AIN1_PIN);
                AIN2_PORT |= (1 << AIN2_PIN);
                OCR0B = speed;
                break;
            case MOTOR_BRAKE:
                AIN1_PORT |= (1 << AIN1_PIN);
                AIN2_PORT |= (1 << AIN2_PIN);
                OCR0B = 255;
                break;
            case MOTOR_STOP:
                AIN1_PORT &= ~(1 << AIN1_PIN);
                AIN2_PORT &= ~(1 << AIN2_PIN);
                OCR0B = 0;
                break;
        }
    } else {  // Right Motor (B)
        switch (direction) {
            case MOTOR_FORWARD:
                BIN1_PORT |= (1 << BIN1_PIN);
                BIN2_PORT &= ~(1 << BIN2_PIN);
                OCR2B = speed;
                break;
            case MOTOR_BACKWARD:
                BIN1_PORT &= ~(1 << BIN1_PIN);
                BIN2_PORT |= (1 << BIN2_PIN);
                OCR2B = speed;
                break;
            case MOTOR_BRAKE:
                BIN1_PORT |= (1 << BIN1_PIN);
                BIN2_PORT |= (1 << BIN2_PIN);
                OCR2B = 255;
                break;
            case MOTOR_STOP:
                BIN1_PORT &= ~(1 << BIN1_PIN);
                BIN2_PORT &= ~(1 << BIN2_PIN);
                OCR2B = 0;
                break;
        }
    }
}

/**
 * @brief Stop both motors
 */
void motors_stop(void) {
    motor_set(0, MOTOR_STOP, 0);
    motor_set(1, MOTOR_STOP, 0);
}

/**
 * @brief Brake both motors (active braking)
 */
void motors_brake(void) {
    motor_set(0, MOTOR_BRAKE, 255);
    motor_set(1, MOTOR_BRAKE, 255);
}

/**
 * @brief Enable motor driver (STBY pin HIGH)
 */
void motors_enable(void) {
    STBY_PORT |= (1 << STBY_PIN);
}

/**
 * @brief Disable motor driver (STBY pin LOW)
 */
void motors_disable(void) {
    STBY_PORT &= ~(1 << STBY_PIN);
}

/**
 * @brief Move forward at specified speed
 * @param speed Speed (0-255)
 */
void motors_forward(uint8_t speed) {
    motor_set(0, MOTOR_FORWARD, speed);
    motor_set(1, MOTOR_FORWARD, speed);
}

/**
 * @brief Move backward at specified speed
 * @param speed Speed (0-255)
 */
void motors_backward(uint8_t speed) {
    motor_set(0, MOTOR_BACKWARD, speed);
    motor_set(1, MOTOR_BACKWARD, speed);
}

/**
 * @brief Turn left (right motor faster)
 * @param speed Base speed (0-255)
 * @param turn_rate Turn rate adjustment (0-255)
 */
void motors_turn_left(uint8_t speed, uint8_t turn_rate) {
    uint8_t left_speed = (speed > turn_rate) ? (speed - turn_rate) : 0;
    uint8_t right_speed = (speed + turn_rate > 255) ? 255 : (speed + turn_rate);
    
    motor_set(0, MOTOR_FORWARD, left_speed);
    motor_set(1, MOTOR_FORWARD, right_speed);
}

/**
 * @brief Turn right (left motor faster)
 * @param speed Base speed (0-255)
 * @param turn_rate Turn rate adjustment (0-255)
 */
void motors_turn_right(uint8_t speed, uint8_t turn_rate) {
    uint8_t left_speed = (speed + turn_rate > 255) ? 255 : (speed + turn_rate);
    uint8_t right_speed = (speed > turn_rate) ? (speed - turn_rate) : 0;
    
    motor_set(0, MOTOR_FORWARD, left_speed);
    motor_set(1, MOTOR_FORWARD, right_speed);
}
