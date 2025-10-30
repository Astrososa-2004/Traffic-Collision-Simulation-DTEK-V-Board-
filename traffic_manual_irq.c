// Contributed jointly by Sami El Essawi and Hamam Khalouf.
#include <stdint.h>
#include <stdbool.h>
#include "platform.h"
#include "timer.h"
#include "gpio.h"
#include "vga.h"
#include "world.h"
#include "vehicle.h"
#include "overlay.h"
#include "hud.h"
#include "sevenseg.h"
#include "collision.h"

/* Framebuffers */
#define FB0 VGA_BASE
#define FB1 (FB0 + (RES_X * RES_Y))

#define FRAME_DELAY_MS 25
#define FLASH_FRAMES   25

/* Edge-detect state for switches */
static uint32_t prev_sw = 0;

int main(void) {
    /* --- Hardware init --- */
    timer_init_irq_1ms();
    gpio_buttons_irq_init();
    switches_irq_init(0x3FF);
    vga_db_init(FB0, FB1);
    sevenseg_init();

    /* --- World + Vehicle systems --- */
    Lights L;
    world_lights_init(&L);
    L.ew = L_GREEN; // Start green for East–West
    L.ns = L_RED;   // Start red for North–South

    VehicleSystem vehEW, vehNS;
    veh_sys_init(&vehEW);
    veh_sys_init(&vehNS);

    uint32_t frame = 0;
    uint32_t next_spawn_ew = 0, next_spawn_ns = 0;
    uint32_t coll_total = 0;
    int coll_frame = 0;
    uint8_t grid_on = 0;
    uint8_t flash_on = 0;
    uint32_t flash_timer = 0;

    leds_write(1);

    for (;;) {
        uint32_t now_ms = frame * FRAME_DELAY_MS;   /* kept in case you log/use it later */
        (void)now_ms;

        uint32_t sw = switches_read();
        uint32_t edges = sw & ~prev_sw;             /* rising edges only */

        /* ---- Manual light control (edge-triggered) ----
           SW4: step EW phase once per press
           SW5: step NS phase once per press
           SW6: hold = force ALL RED (momentary)
           SW7: toggle grid overlay once per press
        */
        if (edges & (1u << 4)) { world_light_step_ew(&L); }
        if (edges & (1u << 5)) { world_light_step_ns(&L); }

        if (sw & (1u << 6)) { L.ew = L_RED; L.ns = L_RED; }  // All red while held
        if (edges & (1u << 7)) { grid_on ^= 1u; }            // Grid toggle on press

        prev_sw = sw;

        /* ---- Draw junction ---- */
        vga_clear(rgb332(0, 100, 0));
        world_draw_base(&L);

        /* ---- Vehicle spawn ---- */
        if (frame >= next_spawn_ew) {
            veh_spawn_EW_left(&vehEW);
            veh_spawn_EW_right(&vehEW);
            next_spawn_ew = frame + 60;
        }
        if (frame >= next_spawn_ns) {
            veh_spawn_NS_top(&vehNS);
            veh_spawn_NS_bottom(&vehNS);
            next_spawn_ns = frame + 90;
        }

        /* ---- Vehicle update ---- */
        veh_update_EW(&vehEW, &L);
        veh_update_NS(&vehNS, &L);

        /* ---- Collision detection ---- */
        coll_frame  = collision_mark_overlaps_dual(&vehEW, &vehNS);
        coll_frame += collision_mark_overlaps(&vehEW);
        coll_frame += collision_mark_overlaps(&vehNS);

        if (coll_frame > 0) {
            coll_total += coll_frame;
            flash_on = 1;
            flash_timer = frame;
            sevenseg_show_crash();
        }

        if (flash_on && (frame - flash_timer > FLASH_FRAMES))
            flash_on = 0;

        /* ---- Draw objects ---- */
        veh_draw(&vehEW);
        veh_draw(&vehNS);
        overlay_draw_grid_if_enabled(grid_on);

        unsigned active = veh_count_active(&vehEW) + veh_count_active(&vehNS);
        hud_draw_bar(active, coll_frame, coll_total);
        collision_draw_banner_if_any(coll_total, flash_on);

        /* ---- End frame ---- */
        vga_db_swap_and_wait();
        delay_ms(FRAME_DELAY_MS);
        frame++;
    }

    return 0;
}
