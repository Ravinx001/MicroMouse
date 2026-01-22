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
#define F_CPU 16000000UL  // 16MHz clock speed
#endif

#define BAUD_RATE 9600    // Serial communication baud rate

// ========== TB6612FNG MOTOR DRIVER PINS ==========
// Motor A (Left Motor)
#define AIN1_PORT   PORTD
#define AIN1_DDR    DDRD
#define AIN1_PIN    PD7   // Arduino D7

#define AIN2_PORT   PORTD
#define AIN2_DDR    DDRD
#define AIN2_PIN    PD6   // Arduino D6

#define PWMA_PORT   PORTD
#define PWMA_DDR    DDRD
#define PWMA_PIN    PD5   // Arduino D5 - OC0B (Timer0 Channel B)

// Motor B (Right Motor)
#define BIN1_PORT   PORTD
#define BIN1_DDR    DDRD
#define BIN1_PIN    PD4   // Arduino D4

#define BIN2_PORT   PORTD
#define BIN2_DDR    DDRD
#define BIN2_PIN    PD2   // Arduino D2

#define PWMB_PORT   PORTD
#define PWMB_DDR    DDRD
#define PWMB_PIN    PD3   // Arduino D3 - OC2B (Timer2 Channel B)

// Standby Pin
#define STBY_PORT   PORTB
#define STBY_DDR    DDRB
#define STBY_PIN    PB0   // Arduino D8

// ========== ULTRASONIC SENSOR PINS ==========
// Left Sensor
#define LEFT_TRIG_PORT   PORTB
#define LEFT_TRIG_DDR    DDRB
#define LEFT_TRIG_PIN    PB1   // Arduino D9

#define LEFT_ECHO_PORT   PORTB
#define LEFT_ECHO_DDR    DDRB
#define LEFT_ECHO_PINREG PINB
#define LEFT_ECHO_PIN    PB2   // Arduino D10

// Front Sensor
#define FRONT_TRIG_PORT   PORTC
#define FRONT_TRIG_DDR    DDRC
#define FRONT_TRIG_PIN    PC4   // Arduino A4

#define FRONT_ECHO_PORT   PORTC
#define FRONT_ECHO_DDR    DDRC
#define FRONT_ECHO_PINREG PINC
#define FRONT_ECHO_PIN    PC5   // Arduino A5

// Right Sensor
#define RIGHT_TRIG_PORT   PORTB
#define RIGHT_TRIG_DDR    DDRB
#define RIGHT_TRIG_PIN    PB3   // Arduino D11

#define RIGHT_ECHO_PORT   PORTB
#define RIGHT_ECHO_DDR    DDRB
#define RIGHT_ECHO_PINREG PINB
#define RIGHT_ECHO_PIN    PB4   // Arduino D12

// ========== WALL FOLLOWING PARAMETERS ==========
#define BASE_SPEED              100    // Base motor speed (0-255)
#define TARGET_WALL_DISTANCE    10.5    // Target distance from side walls (cm)
#define FRONT_STOP_DISTANCE     10      // Stop distance from front wall (cm)
#define CORRECTION_SPEED        15     // Speed adjustment for corrections
#define MIN_WALL_DISTANCE       2      // Minimum safe distance from walls (cm)
#define MAX_WALL_DISTANCE       20     // Maximum distance to consider wall present (cm)
#define CENTER_ERROR_THRESHOLD  3      // Error threshold for centering (cm)

// ========== SENSOR PARAMETERS ==========
#define ULTRASONIC_TIMEOUT      20000  // Timeout in microseconds (20ms)
#define NO_OBSTACLE_DISTANCE    999    // Return value when no obstacle detected
#define SENSOR_DELAY_MS         100    // Delay between sensor readings

// ========== DEBUG CONFIGURATION ==========
#define DEBUG_LED_PORT  PORTB
#define DEBUG_LED_DDR   DDRB
#define DEBUG_LED_PIN   PB5   // Built-in LED on Arduino D13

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
