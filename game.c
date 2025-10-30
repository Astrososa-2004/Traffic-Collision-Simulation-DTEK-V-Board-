// Contributed jointly by Sami El Essawi and Hamam Khalouf.
#include "game.h"

void game_timer_init(GameTimer* gt){
    gt->start_ms = 0;
    gt->end_ms   = 0;
    gt->running  = 0;
    gt->over     = 0;
}

void game_timer_begin(GameTimer* gt, uint32_t now_ms){
    gt->start_ms = now_ms;
    gt->end_ms   = now_ms + GAME_DURATION_SEC * 1000u;
    gt->running  = 1;
    gt->over     = 0;
}

uint32_t game_time_left_sec(const GameTimer* gt, uint32_t now_ms){
    if (!gt->running) return GAME_DURATION_SEC;
    if (now_ms >= gt->end_ms) return 0;
    return (gt->end_ms - now_ms) / 1000u;
}

int game_time_is_over(const GameTimer* gt, uint32_t now_ms){
    return gt->running && (now_ms >= gt->end_ms);
}