// Contributed jointly by Sami El Essawi and Hamam Khalouf.
#ifndef BG_H
#define BG_H

#include <stdint.h>
#include "vga.h"      // Ensures RES_X and RES_Y are defined
#include "platform.h" 
#include "world.h"    

// DECLARATION: This makes 'junction' visible to other files.
extern const unsigned char junction[RES_Y][RES_X];

// Function prototype (Implemented in world.c)
void world_draw_base(const Lights* L);

#endif // BG_H
