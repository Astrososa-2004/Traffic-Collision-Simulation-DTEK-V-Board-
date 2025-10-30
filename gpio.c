// Contributed by Hamam Khalouf: implemented VGA rendering, hardware configuration, and interrupt/timer systems.
#include "platform.h"
#include "gpio.h"

/* Buttons PIO */
#define PIO_DATA        (BUTTON_BASE + 0x00)
#define PIO_DIR         (BUTTON_BASE + 0x04)
#define PIO_IRQMASK     (BUTTON_BASE + 0x08)
#define PIO_EDGECAP     (BUTTON_BASE + 0x0C)

uint32_t buttons_read(void){ return REG32(PIO_DATA); }
void     leds_write(uint32_t v){ REG32(LED_BASE) = v; }

void gpio_buttons_irq_init(void){
    REG32(PIO_DIR)     = 0x00000000u;   /* inputs */
    REG32(PIO_EDGECAP) = 0xFFFFFFFFu;   /* clear any stale edge */
    REG32(PIO_IRQMASK) = 0x00000001u;   /* enable BTN0 edge IRQ */
}

/* Switches PIO */
#define SW_BASE      SWITCH_BASE
#define SW_DATA      (SW_BASE + 0x00)
#define SW_DIR       (SW_BASE + 0x04)
#define SW_IRQMASK   (SW_BASE + 0x08)
#define SW_EDGECAP   (SW_BASE + 0x0C)

uint32_t switches_read(void){ return REG32(SW_DATA); }

void switches_irq_init(uint32_t mask){
    REG32(SW_DIR)     = 0x00000000u; /* inputs */
    REG32(SW_EDGECAP) = 0xFFFFFFFFu; /* clear edges */
    REG32(SW_IRQMASK) = mask;        /* enable selected switches */
}

uint32_t switches_take_edges(uint32_t mask){
    uint32_t ec = REG32(SW_EDGECAP) & mask;
    if (ec) REG32(SW_EDGECAP) = ec;  /* write-1-to-clear */
    return ec;
}