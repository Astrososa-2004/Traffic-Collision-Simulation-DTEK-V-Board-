// Contributed by Hamam Khalouf: implemented VGA rendering, hardware configuration, and interrupt/timer systems.
#ifndef INTERRUPT_H
#define INTERRUPT_H
#include <stdint.h>

/* ISR-shared flags */
extern volatile uint32_t g_ms_ticks; /* 1 ms tick counter */
extern volatile uint8_t  g_btn0_edge;/* set on BTN0 rising edge */
extern volatile uint32_t g_sw_edges; /* switches edge bits */

/* Setup trap handler and enable M-mode interrupts */
void interrupts_init(void);

/* Helpers */
static inline uint32_t millis(void) { return g_ms_ticks; }
static inline uint8_t  take_btn0_edge(void){ uint8_t v=g_btn0_edge; g_btn0_edge=0; return v; }
static inline uint32_t take_sw_edges(uint32_t mask){ uint32_t v=g_sw_edges & mask; g_sw_edges &= ~mask; return v; }

#endif