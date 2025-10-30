// Contributed by Sami El Essawi: implemented vehicle logic, collision detection, and main control.
#include <stdint.h>
#include "collision.h"
#include "vehicle.h"
#include "vga.h"

/* -------------------------------------------------------------------------- */
/* Helper: Check AABB overlap                                                 */
/* -------------------------------------------------------------------------- */
static int overlap(const Vehicle* a, const Vehicle* b) {
    return !(a->x + a->w <= b->x || b->x + b->w <= a->x ||
             a->y + a->h <= b->y || b->y + b->h <= a->y);
}

/* -------------------------------------------------------------------------- */
/* Mark collisions within a single system                                    */
/* -------------------------------------------------------------------------- */
int collision_mark_overlaps(VehicleSystem* sys) {
    int pairs = 0;
    for (int i = 0; i < VEH_MAX; ++i) {
        Vehicle* a = &sys->cars[i];
        if (!a->active) continue;

        for (int j = i + 1; j < VEH_MAX; ++j) {
            Vehicle* b = &sys->cars[j];
            if (!b->active) continue;

            if (overlap(a, b)) {
                a->collided = b->collided = 1;
                pairs++;
            }
        }
    }
    return pairs;
}

/* -------------------------------------------------------------------------- */
/* Mark collisions between two systems (EW vs NS)                             */
/* -------------------------------------------------------------------------- */
int collision_mark_overlaps_dual(VehicleSystem* A, VehicleSystem* B) {
    int pairs = 0;
    for (int i = 0; i < VEH_MAX; ++i) {
        Vehicle* a = &A->cars[i];
        if (!a->active) continue;

        for (int j = 0; j < VEH_MAX; ++j) {
            Vehicle* b = &B->cars[j];
            if (!b->active) continue;

            if (overlap(a, b)) {
                a->collided = b->collided = 1;
                pairs++;
            }
        }
    }
    return pairs;
}

/* -------------------------------------------------------------------------- */
/* Draw “CRASH!” banner (stable, non-flickering)                              */
/* -------------------------------------------------------------------------- */
void collision_draw_banner_if_any(uint32_t coll_total, uint8_t flash_on) {
    if (coll_total > 0 && flash_on) {
        // Draw banner background
        vga_fillrect(0, 0, RES_X, 16, rgb332(0x60, 0x60, 0xA0));  // deep blue banner

        // Draw centered “CRASH!” text in white
        const char* msg = "CRASH!";
        int len = 6;
        int start_x = (RES_X / 2) - (len * 4);  // center roughly
        for (int i = 0; i < len; ++i) {
            int x = start_x + i * 8;
            for (int y = 4; y < 12; ++y) {
                for (int w = 0; w < 6; ++w) {
                    vga_putpixel(x + w, y, rgb332(0xFF, 0xFF, 0xFF)); // white text
                }
            }
        }
    }
}
