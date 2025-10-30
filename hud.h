// Contributed by Hamam Khalouf: implemented VGA rendering, hardware configuration, and interrupt/timer systems.
#ifndef HUD_H
#define HUD_H
#include <stdint.h>

void hud_draw_label(int x, int y, const char* txt);
void hud_draw_uint(int x, int y, unsigned v);
void hud_draw_bar(unsigned active, unsigned coll_frame, unsigned coll_total);

#endif