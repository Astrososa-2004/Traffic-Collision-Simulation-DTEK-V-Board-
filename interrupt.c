// Contributed by Hamam Khalouf: implemented VGA rendering, hardware configuration, and interrupt/timer systems.
#include <stdint.h>
#include "platform.h"
#include "interrupt.h"  /* Updated to match provided header */

/* Shared flags used elsewhere */
volatile uint32_t g_ms_ticks = 0;
volatile uint8_t  g_btn0_edge = 0;
volatile uint32_t g_sw_edges  = 0;

/* ---- Device-local ISRs ---- */
static inline void timer_isr(void){
    REG32(TMR_STATUS) = 0;      /* clear overflow/TO */
    g_ms_ticks++;
}
static inline void button_isr(void){
    g_btn0_edge = 1;
    REG32(BUTTON_BASE + 0x0C) = 0x1u;   /* PIO edgecapture: write-1-to-clear BTN0 */
}
static inline void switches_isr(void){
    uint32_t ec = REG32(SWITCH_BASE + 0x0C);  /* read edgecapture */
    g_sw_edges |= ec;
    REG32(SWITCH_BASE + 0x0C) = ec;           /* write-1-to-clear latched edges */
}

/* ---- REQUIRED by boot.S (called from external_irq) ---- */
void handle_interrupt(void){
    unsigned mcause;
    asm volatile("csrr %0, mcause" : "=r"(mcause));
    unsigned code = mcause & 0x7FFFFFFFu;   /* bit31=1 for IRQ; low bits = code */

    /* SoC mapping: 16=timer, 17=switches, 18=buttons */
    switch (code){
        case 16: timer_isr();    break;
        case 17: switches_isr(); break;
        case 18: button_isr();   break;
        default:                 break;
    }
}

/* Some boot.S or support libs also define this. Make ours WEAK to avoid clash. */
void __attribute__((weak)) handle_exception(void){}

/* Enable M-mode interrupts (boot.S sets mtvec) */
void interrupts_init(void){
    unsigned mie; asm volatile("csrr %0, mie" : "=r"(mie));
    mie |= (1u<<16) | (1u<<17) | (1u<<18);   /* enable our three IRQ lines */
    asm volatile("csrw mie, %0" :: "r"(mie));

    unsigned mstatus; asm volatile("csrr %0, mstatus" : "=r"(mstatus));
    mstatus |= (1u<<3);                      /* global MIE */
    asm volatile("csrw mstatus, %0" :: "r"(mstatus));
}