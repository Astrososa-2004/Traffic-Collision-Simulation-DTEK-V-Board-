// Contributed jointly by Sami El Essawi and Hamam Khalouf.
#ifndef SPRITE_H
#define SPRITE_H
#include <stdint.h>

typedef struct {
    int w, h;
    const uint8_t* pixels; /* 8bpp RGB332 */
} Sprite;

void sprite_draw(int x, int y, const Sprite* s, int colorkey /* -1 = no key */);

#endif