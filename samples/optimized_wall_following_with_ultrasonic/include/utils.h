/**
 * @file utils.h
 * @brief Utility functions and timing
 * @author Your Name
 * @date October 25, 2025
 * 
 * Provides timing functions, math utilities, and helper functions
 */

#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>
#include <avr/io.h>

/**
 * @brief Initialize system timer for millis() and micros()
 */
void timer_init(void);

/**
 * @brief Get milliseconds since program start
 * @return Milliseconds count
 */
uint32_t millis(void);

/**
 * @brief Get microseconds since program start
 * @return Microseconds count
 */
uint32_t micros(void);

/**
 * @brief Delay for specified milliseconds
 * @param ms Milliseconds to delay
 */
void delay_ms(uint16_t ms);

/**
 * @brief Delay for specified microseconds
 * @param us Microseconds to delay
 */
void delay_us(uint16_t us);

/**
 * @brief Constrain a value between min and max
 * @param value Value to constrain
 * @param min Minimum value
 * @param max Maximum value
 * @return Constrained value
 */
int16_t constrain(int16_t value, int16_t min, int16_t max);

/**
 * @brief Map a value from one range to another
 * @param x Value to map
 * @param in_min Input range minimum
 * @param in_max Input range maximum
 * @param out_min Output range minimum
 * @param out_max Output range maximum
 * @return Mapped value
 */
int32_t map(int32_t x, int32_t in_min, int32_t in_max, int32_t out_min, int32_t out_max);

/**
 * @brief Absolute value function
 * @param x Input value
 * @return Absolute value
 */
int32_t abs_val(int32_t x);

#endif // UTILS_H
