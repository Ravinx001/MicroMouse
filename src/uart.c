/**
 * @file uart.c
 * @brief UART/Serial communication implementation
 * @author Your Name
 * @date October 25, 2025
 */

#include "uart.h"
#include "config.h"
#include <avr/io.h>
#include <stdlib.h>

void uart_init(uint32_t baud) {
    // Calculate UBRR value from baud rate
    uint16_t ubrr = F_CPU / 16 / baud - 1;
    
    // Set baud rate
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)ubrr;
    
    // Enable receiver and transmitter
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);
    
    // Set frame format: 8 data bits, 1 stop bit, no parity
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_transmit(char data) {
    // Wait for empty transmit buffer
    while (!(UCSR0A & (1 << UDRE0)));
    
    // Put data into buffer, sends the data
    UDR0 = data;
}

char uart_receive(void) {
    // Wait for data to be received
    while (!(UCSR0A & (1 << RXC0)));
    
    // Get and return received data from buffer
    return UDR0;
}

void uart_print(const char *str) {
    while (*str) {
        uart_transmit(*str++);
    }
}

void uart_println(const char *str) {
    uart_print(str);
    uart_transmit('\r');
    uart_transmit('\n');
}

void uart_print_int(int32_t value) {
    char buffer[12]; // Enough for 32-bit int with sign
    itoa(value, buffer, 10);
    uart_print(buffer);
}

void uart_print_uint(uint32_t value) {
    char buffer[11]; // Enough for 32-bit unsigned int
    ultoa(value, buffer, 10);
    uart_print(buffer);
}

void uart_print_float(float value, uint8_t decimals) {
    // Handle negative numbers
    if (value < 0) {
        uart_transmit('-');
        value = -value;
    }
    
    // Extract integer part
    int32_t int_part = (int32_t)value;
    uart_print_int(int_part);
    
    // Extract decimal part
    if (decimals > 0) {
        uint8_t i;
        uart_transmit('.');
        
        float decimal_part = value - (float)int_part;
        for (i = 0; i < decimals; i++) {
            decimal_part *= 10;
            uint8_t digit = (uint8_t)decimal_part;
            uart_transmit('0' + digit);
            decimal_part -= digit;
        }
    }
}

uint8_t uart_available(void) {
    return (UCSR0A & (1 << RXC0)) ? 1 : 0;
}
