// Contributed jointly by Sami El Essawi and Hamam Khalouf.
#ifndef PLATFORM_H
#define PLATFORM_H
#include <stdint.h>
#ifndef HAS_WFI
#define HAS_WFI 0   /* set to 1 only if your core implements WFI without trapping */
#endif

/* ===== Memory map (DTEK-V / DE10-Lite style) ===== */
#define LED_BASE        0x04000000u
#define SWITCH_BASE     0x04000010u
#define TIMER_BASE      0x04000020u   /* Intel Interval Timer (30 MHz) */
#define BUTTON_BASE     0x040000D0u   /* PIO input (buttons) */
#define VGA_DMA_BASE    0x04000100u   /* Pixel Buffer DMA regs */
#define VGA_BASE        0x08000000u   /* 320x240x8bpp framebuffer */

/* VGA geometry */
#define VGA_W 320
#define VGA_H 240

/* ===== Intel Interval Timer (32-bit) =====
   STATUS: bit0=TO (timeout)
   CONTROL: bit0=ITO, bit1=CONT, bit2=START, bit3=STOP
   PERIODL/H: write (period-1) split into 16-bit halves
*/
#define TMR_STATUS   (TIMER_BASE + 0x00)
#define TMR_CONTROL  (TIMER_BASE + 0x04)
#define TMR_PERIODL  (TIMER_BASE + 0x08)
#define TMR_PERIODH  (TIMER_BASE + 0x0C)

#define TMR_STAT_TO   (1u<<0)
#define TMR_CTL_ITO   (1u<<0)
#define TMR_CTL_CONT  (1u<<1)
#define TMR_CTL_START (1u<<2)
#define TMR_CTL_STOP  (1u<<3)

/* ===== Pixel Buffer DMA ===== */
#define VGA_DMA_BUFFER (VGA_DMA_BASE + 0x00) /* write -> request swap */
#define VGA_DMA_BACK   (VGA_DMA_BASE + 0x04) /* set back buffer addr */
#define VGA_DMA_STAT   (VGA_DMA_BASE + 0x0C) /* bit0 S=1 while swapping */

/* ===== MMIO helpers ===== */
#define REG32(a) (*(volatile uint32_t*)(uintptr_t)(a))
#define REG16(a) (*(volatile uint16_t*)(uintptr_t)(a))
#define REG8(a)  (*(volatile uint8_t *)(uintptr_t)(a))

/* RGB332 pack (8-bit color for VGA) */
static inline uint8_t rgb332(uint8_t r, uint8_t g, uint8_t b){
    return (r & 0xE0) | ((g & 0xE0) >> 3) | ((b & 0xC0) >> 6);
}

#endif