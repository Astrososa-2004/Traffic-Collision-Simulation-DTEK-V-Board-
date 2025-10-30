// Contributed by Hamam Khalouf: implemented VGA rendering, hardware configuration, and interrupt/timer systems.
#include <stdint.h>
#include "platform.h"
#include "vga.h"

volatile uint8_t* __vga_front = 0;
volatile uint8_t* __vga_back  = 0;

/* --- Internal helpers --- */
static inline void fill_bytes(uint8_t* dst, uint8_t val, int len) {
    for (int i = 0; i < len; ++i) dst[i] = val;
}
static inline void copy_bytes(uint8_t* dst, const uint8_t* src, int len) {
    for (int i = 0; i < len; ++i) dst[i] = src[i];
}

/* --- Initialization --- */
void vga_db_init(uint32_t fb_front_addr, uint32_t fb_back_addr) {
    __vga_front = (volatile uint8_t*)(uintptr_t)fb_front_addr;
    __vga_back  = (volatile uint8_t*)(uintptr_t)fb_back_addr;

    for (int i = 0; i < VGA_W * VGA_H; ++i) {
        ((uint8_t*)__vga_front)[i] = 0x00;
        ((uint8_t*)__vga_back )[i] = 0x00;
    }

    REG32(VGA_DMA_BACK)   = fb_back_addr;
    REG32(VGA_DMA_BUFFER) = fb_front_addr;
}

/* --- Utility to clamp rectangles --- */
static inline void clamp_rect(int* x, int* y, int* w, int* h) {
    if (*x < 0) { *w += *x; *x = 0; }
    if (*y < 0) { *h += *y; *y = 0; }
    if (*x + *w > VGA_W) *w = VGA_W - *x;
    if (*y + *h > VGA_H) *h = VGA_H - *y;
    if (*w < 0) *w = 0;
    if (*h < 0) *h = 0;
}

/* --- Basic draw primitives --- */
void vga_clear(uint8_t c) {
    fill_bytes((uint8_t*)__vga_back, c, VGA_W * VGA_H);
}

void vga_putpixel(int x, int y, uint8_t c) {
    if ((unsigned)x >= VGA_W || (unsigned)y >= VGA_H) return;
    __vga_back[y * VGA_W + x] = c;
}

void vga_fillrect(int x, int y, int w, int h, uint8_t c) {
    clamp_rect(&x, &y, &w, &h);
    if (w <= 0 || h <= 0) return;
    uint8_t* row = (uint8_t*)__vga_back + y * VGA_W + x;
    for (int j = 0; j < h; ++j) {
        fill_bytes(row, c, w);
        row += VGA_W;
    }
}

/* --- Image drawing --- */
void vga_blit_image(int x, int y, int w, int h, const uint8_t* img) {
    clamp_rect(&x, &y, &w, &h);
    if (w <= 0 || h <= 0) return;
    const uint8_t* src = img;
    uint8_t* dst = (uint8_t*)__vga_back + y * VGA_W + x;
    for (int j = 0; j < h; ++j) {
        copy_bytes(dst, src, w);
        src += w; dst += VGA_W;
    }
}

void vga_blit_image_ck(int x, int y, int w, int h, const uint8_t* img, uint8_t key) {
    clamp_rect(&x, &y, &w, &h);
    if (w <= 0 || h <= 0) return;
    const uint8_t* src = img;
    uint8_t* dst = (uint8_t*)__vga_back + y * VGA_W + x;
    for (int j = 0; j < h; ++j) {
        for (int i = 0; i < w; ++i) {
            uint8_t p = src[i];
            if (p != key) dst[i] = p;
        }
        src += w; dst += VGA_W;
    }
}

void vga_blit_2d_array(int x, int y, int w, int h, const uint8_t img[][w], int key) {
    clamp_rect(&x, &y, &w, &h);
    if (w <= 0 || h <= 0) return;
    uint8_t* dst = (uint8_t*)__vga_back + y * VGA_W + x;
    for (int j = 0; j < h; ++j) {
        if (key >= 0) {
            for (int i = 0; i < w; ++i) {
                uint8_t p = img[j][i];
                if (p != (uint8_t)key) dst[i] = p;
            }
        } else {
            copy_bytes(dst, img[j], w);
        }
        dst += VGA_W;
    }
}

/* --- Page flip --- */
void vga_db_swap_and_wait(void) {
    REG32(VGA_DMA_BACK) = (uint32_t)(uintptr_t)__vga_back;
    REG32(VGA_DMA_BUFFER) = (uint32_t)(uintptr_t)__vga_back;

    while (REG32(VGA_DMA_STAT) & 1u);

    volatile uint8_t* tmp = __vga_front;
    __vga_front = __vga_back;
    __vga_back  = tmp;
}

/* =====================================================
   Simple 6x8 Text Renderer (non-destructive for cars/lights)
   ===================================================== */
static const uint8_t font6x8[96][8] = {
    ['0'-32] = {0x3E,0x51,0x49,0x45,0x3E,0,0,0},
    ['1'-32] = {0x00,0x42,0x7F,0x40,0x00,0,0,0},
    ['2'-32] = {0x42,0x61,0x51,0x49,0x46,0,0,0},
    ['3'-32] = {0x21,0x41,0x45,0x4B,0x31,0,0,0},
    ['4'-32] = {0x18,0x14,0x12,0x7F,0x10,0,0,0},
    ['5'-32] = {0x27,0x45,0x45,0x45,0x39,0,0,0},
    ['6'-32] = {0x3C,0x4A,0x49,0x49,0x30,0,0,0},
    ['7'-32] = {0x01,0x71,0x09,0x05,0x03,0,0,0},
    ['8'-32] = {0x36,0x49,0x49,0x49,0x36,0,0,0},
    ['9'-32] = {0x06,0x49,0x49,0x29,0x1E,0,0,0},
    ['A'-32] = {0x7E,0x09,0x09,0x09,0x7E,0,0,0},
    ['C'-32] = {0x3E,0x41,0x41,0x41,0x22,0,0,0},
    ['E'-32] = {0x7F,0x49,0x49,0x49,0x41,0,0,0},
    ['G'-32] = {0x3E,0x41,0x49,0x49,0x7A,0,0,0},
    ['M'-32] = {0x7E,0x04,0x08,0x04,0x7E,0,0,0},
    ['O'-32] = {0x3E,0x41,0x41,0x41,0x3E,0,0,0},
    ['R'-32] = {0x7E,0x09,0x19,0x29,0x46,0,0,0},
    ['S'-32] = {0x26,0x49,0x49,0x49,0x32,0,0,0},
    ['H'-32] = {0x7F,0x08,0x08,0x08,0x7F,0,0,0},
    ['!'-32] = {0x00,0x00,0x7D,0x00,0x00,0,0,0},
    [' ' -32] = {0x00,0x00,0x00,0x00,0x00,0,0,0},
};

void vga_text(int x, int y, const char* str, uint8_t color) {
    int cx = x;
    while (*str) {
        char c = *str++;
        if (c == '\n') { y += 9; cx = x; continue; }
        if (c < 32 || c > 126) { cx += 6; continue; }

        const uint8_t* glyph = font6x8[c - 32];
        for (int row = 0; row < 8; ++row) {
            uint8_t bits = glyph[row];
            for (int col = 0; col < 6; ++col) {
                if (bits & (1 << (5 - col))) {
                    int px = cx + col;
                    int py = y + row;
                    if ((unsigned)px < VGA_W && (unsigned)py < VGA_H) {
                        uint8_t old = __vga_back[py * VGA_W + px];
                        if (old == 0x00 || old == 0x10)
                            __vga_back[py * VGA_W + px] = color;
                    }
                }
            }
        }
        cx += 6;
    }
}
