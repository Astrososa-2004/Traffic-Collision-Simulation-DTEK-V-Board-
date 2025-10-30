// Contributed by Hamam Khalouf: implemented VGA rendering, hardware configuration, and interrupt/timer systems.
#ifndef VGA_DRV_H
#define VGA_DRV_H
#include <stdint.h>
#include "platform.h"  // For VGA_BASE, REG32

#ifdef __cplusplus
extern "C" {
#endif

#define RES_X 320  /* Screen width */
#define RES_Y 240  /* Screen height */

void vga_db_init(uint32_t fb_front_addr, uint32_t fb_back_addr);
void vga_clear(uint8_t c);
void vga_putpixel(int x, int y, uint8_t c);
void vga_fillrect(int x, int y, int w, int h, uint8_t c);
void vga_blit_image(int x, int y, int w, int h, const uint8_t* img);
void vga_blit_image_ck(int x, int y, int w, int h, const uint8_t* img, uint8_t key);
void vga_blit_2d_array(int x, int y, int w, int h, const uint8_t img[][w], int key);
void vga_db_swap_and_wait(void);


extern volatile uint8_t* __vga_front;
extern volatile uint8_t* __vga_back;

#ifdef __cplusplus
}
#endif

#endif // VGA_DRV_H
