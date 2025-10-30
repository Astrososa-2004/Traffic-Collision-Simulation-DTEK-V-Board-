// Contributed jointly by Sami El Essawi and Hamam Khalouf.
#ifndef GAME_H
#define GAME_H
#include <stdint.h>

#define GAME_DURATION_SEC (12u*60u)  /* 12 minutes */

typedef struct {
    uint32_t start_ms;
    uint32_t end_ms;
    uint8_t  running;
    uint8_t  over;
} GameTimer;

void     game_timer_init(GameTimer* gt);
void     game_timer_begin(GameTimer* gt, uint32_t now_ms);
uint32_t game_time_left_sec(const GameTimer* gt, uint32_t now_ms);
int      game_time_is_over(const GameTimer* gt, uint32_t now_ms);

#endif