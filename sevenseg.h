// Contributed by Hamam Khalouf: implemented VGA rendering, hardware configuration, and interrupt/timer systems.
#ifndef SEVENSEG_H
#define SEVENSEG_H
#include <stdint.h>
void sevenseg_init(void);
void sevenseg_raw_write(int idx, uint8_t raw); /* active-low (gfedcba) */
void sevenseg_show_time_mmss(uint8_t mm, uint8_t ss);
void sevenseg_show_start(void);
void sevenseg_show_crash(void);
void sevenseg_show_ulose(void);
#endif