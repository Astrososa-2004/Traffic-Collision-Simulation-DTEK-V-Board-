// Contributed jointly by Sami El Essawi and Hamam Khalouf.
#ifndef WORLD_H
#define WORLD_H

#include <stdint.h>
#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef enum { L_RED, L_GREEN } LightState;

typedef struct {
    LightState ew;
    LightState ns;
} Lights;

extern const int WORLD_STOP_X;
extern const int WORLD_STOP_Y;

void world_lights_init(Lights* L);
void world_draw_base(const Lights* L);
void world_light_step_ew(Lights* L);
void world_light_step_ns(Lights* L);

#endif
