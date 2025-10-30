// Contributed by Hamam Khalouf: implemented VGA rendering, hardware configuration, and interrupt/timer systems.
#ifndef GPIO_H
#define GPIO_H
#include <stdint.h>

/* LEDs + Buttons */
uint32_t buttons_read(void);
void     leds_write(uint32_t v);
void     gpio_buttons_irq_init(void);

/* Switches (PIO) */
void     switches_irq_init(uint32_t mask);
uint32_t switches_read(void);
uint32_t switches_take_edges(uint32_t mask);

#endif