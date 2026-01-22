/**
 * @file utils.c
 * @brief Utility functions and timing implementation
 * @author Your Name
 * @date October 25, 2025
 */

#include "utils.h"
#include "config.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

// Timer overflow counter for millis() and micros()
volatile uint32_t timer0_overflow_count = 0;
volatile uint32_t timer0_millis = 0;

/**
 * @brief Timer0 overflow interrupt for millis() tracking
 */
ISR(TIMER0_OVF_vect) {
    // Timer0 overflows every 1.024ms at 16MHz with prescaler 64
    timer0_overflow_count++;
    timer0_millis += 1; // Approximately 1ms (actually 1.024ms)
}

void timer_init(void) {
    // Configure Timer0 for millis() and micros() tracking
    // Normal mode, prescaler = 64
    TCCR0A = 0;
    TCCR0B = (1 << CS01) | (1 << CS00); // Prescaler 64
    
    // Enable overflow interrupt
    TIMSK0 = (1 << TOIE0);
    
    // Enable global interrupts
    sei();
}

uint32_t millis(void) {
    uint32_t m;
    uint8_t oldSREG = SREG;
    
    // Disable interrupts while reading
    cli();
    m = timer0_millis;
    SREG = oldSREG;
    
    return m;
}

uint32_t micros(void) {
    uint32_t m;
    uint8_t t;
    uint8_t oldSREG = SREG;
    
    cli();
    m = timer0_overflow_count;
    t = TCNT0;
    
    // Check if overflow flag is set
    if ((TIFR0 & (1 << TOV0)) && (t < 255)) {
        m++;
    }
    
    SREG = oldSREG;
    
    // Each count is 4 microseconds (16MHz / 64 prescaler)
    // Each overflow is 256 * 4 = 1024 microseconds
    return (m * 1024) + (t * 4);
}

void delay_ms(uint16_t ms) {
    while (ms--) {
        _delay_ms(1);
    }
}

void delay_us(uint16_t us) {
    while (us > 0) {
        if (us >= 10) {
            _delay_us(10);
            us -= 10;
        } else {
            _delay_us(1);
            us--;
        }
    }
}

int16_t constrain(int16_t value, int16_t min, int16_t max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

int32_t map(int32_t x, int32_t in_min, int32_t in_max, int32_t out_min, int32_t out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

int32_t abs_val(int32_t x) {
    return (x < 0) ? -x : x;
}
