/**
 * @file uart.h
 * @brief UART/Serial communication interface
 * @author Your Name
 * @date October 25, 2025
 * 
 * Provides serial communication functions for debugging and monitoring
 */

#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <avr/io.h>

/**
 * @brief Initialize UART communication
 * @param baud Baud rate (e.g., 9600, 115200)
 */
void uart_init(uint32_t baud);

/**
 * @brief Transmit a single character
 * @param data Character to transmit
 */
void uart_transmit(char data);

/**
 * @brief Receive a single character (blocking)
 * @return Received character
 */
char uart_receive(void);

/**
 * @brief Print a null-terminated string
 * @param str String to print
 */
void uart_print(const char *str);

/**
 * @brief Print a string with newline
 * @param str String to print
 */
void uart_println(const char *str);

/**
 * @brief Print an integer value
 * @param value Integer to print
 */
void uart_print_int(int32_t value);

/**
 * @brief Print an unsigned integer value
 * @param value Unsigned integer to print
 */
void uart_print_uint(uint32_t value);

/**
 * @brief Print a floating point value
 * @param value Float to print
 * @param decimals Number of decimal places
 */
void uart_print_float(float value, uint8_t decimals);

/**
 * @brief Check if data is available to read
 * @return 1 if data available, 0 otherwise
 */
uint8_t uart_available(void);

#endif // UART_H
