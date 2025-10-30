// Contributed jointly by Sami El Essawi and Hamam Khalouf.
#include "sprite.h"
#include "vga.h"

void sprite_draw(int x,int y,const Sprite* s,int colorkey){
    if (!s || !s->pixels) return;
    if (colorkey >= 0)
        vga_blit_image_ck(x,y,s->w,s->h,s->pixels,(uint8_t)colorkey);
    else
        vga_blit_image(x,y,s->w,s->h,s->pixels);
}