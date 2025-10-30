// Contributed by Hamam Khalouf: implemented VGA rendering, hardware configuration, and interrupt/timer systems.
#ifndef OVERLAY_H
#define OVERLAY_H
#include <stdint.h>

/* Grid overlay uploaded by host (320x240), magenta color-key (RGB332 0xE3) */
#define GRID_ADDR   0x00120000u
#define GRID_W      320
#define GRID_H      240
#define GRID_KEY    0xE3

void overlay_draw_grid_if_enabled(uint8_t grid_on);

#endif