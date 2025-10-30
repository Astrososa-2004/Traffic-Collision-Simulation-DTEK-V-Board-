// Contributed by Hamam Khalouf: implemented VGA rendering, hardware configuration, and interrupt/timer systems.
#include "platform.h"
#include "timer.h"

/* 1 ms polling timer (30 MHz -> 30,000 cycles) */
void timer_init_1ms(void) {
    REG32(TMR_CONTROL) = (1u<<3); /* STOP */
    const uint32_t period = 30000u;
    REG32(TMR_PERIODL) = (period - 1u) & 0xFFFFu;
    REG32(TMR_PERIODH) = ((period - 1u) >> 16) & 0xFFFFu;
    REG32(TMR_STATUS)  = 0;       /* clear TO */
    REG32(TMR_CONTROL) = (1u<<2) | (1u<<1); /* START|CONT */
}

/* Busy-wait ms delays using TO polling */
void delay_ms(uint32_t ms) {
    for (uint32_t i = 0; i < ms; ++i) {
        while ((REG32(TMR_STATUS) & 1u) == 0u) { /* wait */ }
        REG32(TMR_STATUS) = 0;
    }
}

/* 1 ms timer with interrupts enabled */
void timer_init_irq_1ms(void) {
    REG32(TMR_CONTROL) = (1u<<3); /* STOP */
    const uint32_t period = 30000u;
    REG32(TMR_PERIODL) = (period - 1u) & 0xFFFFu;
    REG32(TMR_PERIODH) = ((period - 1u) >> 16) & 0xFFFFu;
    REG32(TMR_STATUS)  = 0; /* clear TO */
    REG32(TMR_CONTROL) = (1u<<0) | (1u<<1) | (1u<<2); /* ITO|CONT|START */
}