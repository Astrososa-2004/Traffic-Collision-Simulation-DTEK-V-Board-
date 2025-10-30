// Contributed by Hamam Khalouf: implemented VGA rendering, hardware configuration, and interrupt/timer systems.
#include "platform.h"
#include "vga.h"
#include "overlay.h"

void overlay_draw_grid_if_enabled(uint8_t grid_on){
    if (!grid_on) return;
    const uint8_t* grid=(const uint8_t*)(uintptr_t)GRID_ADDR;
    vga_blit_image_ck(0,0,GRID_W,GRID_H, grid, GRID_KEY);
}