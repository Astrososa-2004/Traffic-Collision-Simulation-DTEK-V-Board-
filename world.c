// Contributed jointly by Sami El Essawi and Hamam Khalouf.
#include "world.h"
#include "vga.h"
#include "bg.h"
#include "platform.h"

/* Intersection center */
const int WORLD_STOP_X = 160;
const int WORLD_STOP_Y = 120;

/* --- Light dimensions --- */
#define LIGHT_W 6
#define LIGHT_H 12

/* --- Adjusted positions (match your PNG) --- */
#define LIGHT_LEFT_X   120
#define LIGHT_RIGHT_X  195
#define LIGHT_TOP_Y     80
#define LIGHT_BOT_Y    165

/* -------------------------------------------------------------------------- */
/* Initialize lights                                                          */
/* -------------------------------------------------------------------------- */
void world_lights_init(Lights* L) {
    L->ew = L_RED;
    L->ns = L_GREEN;
}

/* -------------------------------------------------------------------------- */
/* Draw a single red/green traffic light box                                  */
/* -------------------------------------------------------------------------- */
static void draw_traffic_light(int x, int y, LightState s) {
    uint8_t red   = rgb332(0xFF, 0x00, 0x00);
    uint8_t green = rgb332(0x00, 0xFF, 0x00);
    uint8_t frame = rgb332(0x20, 0x20, 0x20);
    uint8_t off   = rgb332(0x40, 0x40, 0x40);

    /* Outer box */
    vga_fillrect(x, y, LIGHT_W, LIGHT_H, frame);

    if (s == L_RED) {
        vga_fillrect(x + 1, y + 1, LIGHT_W - 2, (LIGHT_H / 2) - 1, red);
        vga_fillrect(x + 1, y + LIGHT_H / 2, LIGHT_W - 2, (LIGHT_H / 2) - 1, off);
    } else {
        vga_fillrect(x + 1, y + 1, LIGHT_W - 2, (LIGHT_H / 2) - 1, off);
        vga_fillrect(x + 1, y + LIGHT_H / 2, LIGHT_W - 2, (LIGHT_H / 2) - 1, green);
    }
}

/* -------------------------------------------------------------------------- */
/* Draw the full map + lights                                                 */
/* -------------------------------------------------------------------------- */
void world_draw_base(const Lights* L) {
    /* Draw map background first */
    vga_blit_2d_array(0, 0, RES_X, RES_Y, junction, -1);

    /* Draw traffic lights in each corner (aligned with PNG) */
    draw_traffic_light(LIGHT_LEFT_X,  LIGHT_TOP_Y, L->ew);   // Left, top
    draw_traffic_light(LIGHT_RIGHT_X, LIGHT_TOP_Y, L->ew);   // Right, top
    draw_traffic_light(LIGHT_LEFT_X,  LIGHT_BOT_Y, L->ns);   // Left, bottom
    draw_traffic_light(LIGHT_RIGHT_X, LIGHT_BOT_Y, L->ns);   // Right, bottom
}

/* -------------------------------------------------------------------------- */
/* Manual toggling helpers for switches                                       */
/* -------------------------------------------------------------------------- */
void world_light_step_ew(Lights* L) {
    // Toggle East–West lights only between red and green
    if (L->ew == L_RED)
        L->ew = L_GREEN;
    else
        L->ew = L_RED;
}

void world_light_step_ns(Lights* L) {
    // Toggle North–South lights only between red and green
    if (L->ns == L_RED)
        L->ns = L_GREEN;
    else
        L->ns = L_RED;
}
