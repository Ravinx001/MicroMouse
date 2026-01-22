/**
 * @file config.h
 * @brief Configuration and pin definitions for MicroMouse
 * @author Your Name
 * @date October 25, 2025
 *
 * Pin mapping for ATmega328P (Arduino Nano compatible)
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <avr/io.h>
#include <stdint.h>

// ========== SYSTEM CONFIGURATION ==========
#ifndef F_CPU
#define F_CPU 16000000UL // 16MHz clock speed
#endif

#define BAUD_RATE 9600 // Serial communication baud rate

// ========== TB6612FNG MOTOR DRIVER PINS ==========
// Motor A (Left Motor)
#define AIN1_PORT PORTD
#define AIN1_DDR DDRD
#define AIN1_PIN PD7 // Arduino D7

#define AIN2_PORT PORTD
#define AIN2_DDR DDRD
#define AIN2_PIN PD6 // Arduino D6

#define PWMA_PORT PORTD
#define PWMA_DDR DDRD
#define PWMA_PIN PD5 // Arduino D5 - OC0B (Timer0 Channel B)

// Motor B (Right Motor)
#define BIN1_PORT PORTD
#define BIN1_DDR DDRD
#define BIN1_PIN PD4 // Arduino D4

#define BIN2_PORT PORTD
#define BIN2_DDR DDRD
#define BIN2_PIN PD2 // Arduino D2

#define PWMB_PORT PORTD
#define PWMB_DDR DDRD
#define PWMB_PIN PD3 // Arduino D3 - OC2B (Timer2 Channel B)

// Standby Pin
#define STBY_PORT PORTB
#define STBY_DDR DDRB
#define STBY_PIN PB0 // Arduino D8

// ========== ULTRASONIC SENSOR PINS ==========
// Left Sensor
#define LEFT_TRIG_PORT PORTC
#define LEFT_TRIG_DDR DDRC
#define LEFT_TRIG_PIN PC4 // Arduino A4

#define LEFT_ECHO_PORT PORTC
#define LEFT_ECHO_DDR DDRC
#define LEFT_ECHO_PINREG PINC
#define LEFT_ECHO_PIN PC5 // Arduino A5

// Front Sensor
#define FRONT_TRIG_PORT PORTB
#define FRONT_TRIG_DDR DDRB
#define FRONT_TRIG_PIN PB1 // Arduino D9

#define FRONT_ECHO_PORT PORTB
#define FRONT_ECHO_DDR DDRB
#define FRONT_ECHO_PINREG PINB
#define FRONT_ECHO_PIN PB2 // Arduino D10

// Right Sensor
#define RIGHT_TRIG_PORT PORTB
#define RIGHT_TRIG_DDR DDRB
#define RIGHT_TRIG_PIN PB3 // Arduino D11

#define RIGHT_ECHO_PORT PORTB
#define RIGHT_ECHO_DDR DDRB
#define RIGHT_ECHO_PINREG PINB
#define RIGHT_ECHO_PIN PB4 // Arduino D12

// ========== MOTOR CONTROL PARAMETERS ==========
#define MOTOR_SPEED 110 // Base motor speed during maze solving (0-255)
                        // Higher = Faster movement | Lower = Slower, more precise
                        // Typical: 80-150 for maze solving

#define TURN_SPEED 80 // Motor speed during turns (0-255)
                      // Lower than MOTOR_SPEED for precise rotation
                      // Too high = overshot turns | Too low = slow turns

// ========== ENCODER PINS ==========
// Left motor encoder A phase on A0 (PC0) - PCINT8
#define LEFT_ENC_A_DDR DDRC
#define LEFT_ENC_A_PORT PORTC
#define LEFT_ENC_A_PIN PINC
#define LEFT_ENC_A_BIT PC0

// Left motor encoder B phase on A1 (PC1) - PCINT9
#define LEFT_ENC_B_DDR DDRC
#define LEFT_ENC_B_PORT PORTC
#define LEFT_ENC_B_PIN PINC
#define LEFT_ENC_B_BIT PC1

// Right motor encoder A phase on A2 (PC2) - PCINT10
#define RIGHT_ENC_A_DDR DDRC
#define RIGHT_ENC_A_PORT PORTC
#define RIGHT_ENC_A_PIN PINC
#define RIGHT_ENC_A_BIT PC2

// Right motor encoder B phase on A3 (PC3) - PCINT11
#define RIGHT_ENC_B_DDR DDRC
#define RIGHT_ENC_B_PORT PORTC
#define RIGHT_ENC_B_PIN PINC
#define RIGHT_ENC_B_BIT PC3

// ========== ENCODER PARAMETERS ==========
#define TICKS_PER_REVOLUTION 356 // Encoder ticks per wheel revolution
                                 // Calibrate using: make calibrate
                                 // Affects turn accuracy - MUST be measured

#define WHEEL_DIAMETER_CM 4.2f // Wheel diameter in centimeters
                               // Measure your actual wheel diameter
                               // Affects distance calculations

#define WHEELBASE_CM 10.0f // Distance between left/right wheels (cm)
                           // Measure center-to-center of wheels
                           // Affects turn angle accuracy

#define TURN_TOLERANCE 5 // Acceptable encoder error in turns (ticks)
                         // Higher = less precise but won't get stuck
                         // Lower = more precise but may oscillate

// ========== TURN COMPENSATION VALUES ==========
// These values fine-tune the calculated encoder ticks for accurate turns
// Adjust based on actual robot testing and serial monitor output

#define TURN_90_COMPENSATION 30.0f  // Extra ticks for 90° turns
                                    // Increase if robot under-rotates (< 90°)
                                    // Decrease if robot over-rotates (> 90°)
                                    // Typical range: 15.0f to 35.0f

#define TURN_180_COMPENSATION 85.0f // Extra ticks for 180° turns
                                    // Separate from 90° to fine-tune independently
                                    // Increase if robot under-rotates (< 180°)
                                    // Decrease if robot over-rotates (> 180°)
                                    // Typical range: 30.0f to 60.0f

// ========== CALCULATED TURN PARAMETERS (DO NOT EDIT) ==========
// Auto-calculated based on wheel dimensions and compensation values above
#define TICKS_90_DEGREE ((uint32_t)((3.14159f * WHEELBASE_CM / 4.0f) / (3.14159f * WHEEL_DIAMETER_CM) * TICKS_PER_REVOLUTION + TURN_90_COMPENSATION))

#define TICKS_180_DEGREE ((uint32_t)((3.14159f * WHEELBASE_CM / 2.0f) / (3.14159f * WHEEL_DIAMETER_CM) * TICKS_PER_REVOLUTION + TURN_180_COMPENSATION))

// ========== ENCODER CORRECTION PARAMETERS ==========
#define ENCODER_CORRECTION_GAIN 0.20f // Strength of encoder-based steering (0.0-1.0)
                                      // Higher = stronger correction for straight line
                                      // Too high = oscillation | Too low = drift

#define ENCODER_MAX_CORRECTION 45 // Maximum speed adjustment from encoders
                                  // Limits how much encoders can change motor speeds
                                  // Prevents jerky movements

#define ENCODER_DEADBAND 5 // Ignore encoder errors below this (ticks)
                           // Prevents correction from tiny differences
                           // Higher = smoother | Lower = more responsive

// ========== WALL FOLLOWING PARAMETERS ==========
#define TARGET_WALL_DISTANCE 8 // Desired distance from walls (cm)
                               // Robot tries to maintain this distance
                               // Too small = risk collision | Too large = less stable

#define MIN_WALL_DISTANCE 2 // Minimum distance to consider wall present (cm)
                            // Readings below this are ignored as noise
                            // Should be > 0 to avoid sensor errors

#define MAX_WALL_DISTANCE 20 // Maximum distance to detect walls (cm)
                             // Readings above this = "no wall detected"
                             // Affects when robot switches wall-follow modes

#define FRONT_STOP_DISTANCE 15 // Stop distance from front wall (cm)
                               // Robot stops/turns when front < this value
                               // Too small = risk collision | Too large = early stops

// ========== PID TUNING PARAMETERS ==========
#define PID_KP 1.2f // Proportional gain - immediate response to error
                    // Higher = faster reaction to walls
                    // Too high = oscillation/wobbling

#define PID_KI 0.03f // Integral gain - corrects steady-state error
                     // Higher = eliminates drift over time
                     // Too high = overshoot and instability

#define PID_KD 0.6f // Derivative gain - dampens oscillations
                    // Higher = smoother, less overshoot
                    // Too high = sluggish response

#define WALL_MAX_CORRECTION 40 // Maximum speed adjustment from wall PID
                               // Limits how aggressively robot corrects
                               // Too high = jerky | Too low = slow correction

#define INTEGRAL_LIMIT 60.0f // Anti-windup limit for integral term
                             // Prevents integral from accumulating too much
                             // Reduces overshoot after long errors

#define DERIVATIVE_FILTER 0.7f // Smoothing factor for derivative (0.0-1.0)
                               // Higher = smoother D term (less noise sensitive)
                               // Lower = more responsive D term

// ========== CONTROL FUSION PARAMETERS ==========
#define ENCODER_WEIGHT 0.4f // Weight for encoder correction (0.0-1.0)
                            // Portion of correction from encoders
                            // Should sum with WALL_WEIGHT to 1.0

#define WALL_WEIGHT 0.6f // Weight for wall correction (0.0-1.0)
                         // Portion of correction from sensors
                         // Should sum with ENCODER_WEIGHT to 1.0

// ========== TIMING PARAMETERS ==========
#define CONTROL_PERIOD_MS 50 // Main control loop update rate (ms)
                             // How often robot adjusts motors
                             // Too fast = jittery | Too slow = sluggish

#define SENSOR_UPDATE_MS 100 // Sensor reading frequency (ms)
                             // How often ultrasonic sensors are read
                             // Too fast = CPU overload | Too slow = delayed reaction

// ========== MAZE SOLVING PARAMETERS ==========
#define MAZE_LEFT_THRESHOLD 20 // Distance for "no left wall" detection (cm)
                               // > this value = opening detected on left
                               // Triggers left turn decision

#define MAZE_FRONT_THRESHOLD 20 // Distance for "no front wall" detection (cm)
                                // > this value = path is clear ahead
                                // Allows forward movement

#define MAZE_RIGHT_THRESHOLD 20 // Distance for "no right wall" detection (cm)
                                // > this value = opening detected on right
                                // Triggers right turn decision

#define MAZE_DECISION_DELAY 200 // Pause before making turn decisions (ms)
                                // Gives sensors time to stabilize
                                // Prevents false readings

#define MAZE_FORWARD_TIME 800 // Time to move forward after turns (ms)
                              // Clears the intersection before next decision
                              // Too short = turn in wrong place | Too long = slow

#define MAZE_OPENING_DELAY 500 // Delay after detecting opening before turning (ms)
                               // Prevents turning at transient gaps
                               // Increase = travel further before turn
                               // Decrease = turn sooner at openings

// ========== SENSOR PARAMETERS ==========
#define ULTRASONIC_TIMEOUT 20000 // Timeout in microseconds (20ms)
#define NO_OBSTACLE_DISTANCE 999 // Return value when no obstacle detected
#define SENSOR_DELAY_MS 100      // Delay between sensor readings

#define SENSOR_FILTER_ALPHA 0.6f // Exponential smoothing factor for sensors (0.0-1.0)
                                 // Higher = more smoothing, less noise
                                 // Lower = more responsive, more noise
                                 // Applied to all ultrasonic sensors

// ========== DEBUG CONFIGURATION ==========
#define DEBUG_LED_PORT PORTB
#define DEBUG_LED_DDR DDRB
#define DEBUG_LED_PIN PB5 // Built-in LED on Arduino D13

// Uncomment to enable debug output
// #define DEBUG_MODE

#ifdef DEBUG_MODE
#define DEBUG_PRINT(x) uart_print(x)
#define DEBUG_PRINTLN(x) uart_println(x)
#define DEBUG_PRINT_INT(x) uart_print_int(x)
#else
#define DEBUG_PRINT(x)
#define DEBUG_PRINTLN(x)
#define DEBUG_PRINT_INT(x)
#endif

#endif // CONFIG_H
