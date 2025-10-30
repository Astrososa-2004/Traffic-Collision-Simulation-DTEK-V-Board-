// Contributed by Hamam Khalouf: implemented VGA rendering, hardware configuration, and interrupt/timer systems.
#ifndef TIMER_H
#define TIMER_H
#include <stdint.h>

/* Polling version (1 ms) */
void timer_init_1ms(void);
void delay_ms(uint32_t ms);

/* Interrupt-driven (1 ms @ 30 MHz) */
void timer_init_irq_1ms(void);

#endif