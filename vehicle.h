// Contributed by Sami El Essawi: implemented vehicle logic, collision detection, and main control.
#ifndef VEHICLE_H
#define VEHICLE_H

#include "platform.h"  // For RES_X, RES_Y
#include "world.h"     // For Lights structure

#define VEH_MAX 16
#define VEH_W 8
#define VEH_H 16

#ifndef LANE_HALF_GAP
#define LANE_HALF_GAP 12  
#endif

/* Horizontal lanes (two distinct Y’s) */
#define L_EW_Y_L2R (WORLD_STOP_Y + LANE_HALF_GAP - VEH_H/2)  /* left -> right lane center */
#define L_EW_Y_R2L (WORLD_STOP_Y - LANE_HALF_GAP - VEH_H/2)  /* right -> left lane center */

/* Vertical lanes (two distinct X’s) */
#define L_NS_X_T2B (WORLD_STOP_X + LANE_HALF_GAP - VEH_W/2)  /* top -> bottom lane center */
#define L_NS_X_B2T (WORLD_STOP_X - LANE_HALF_GAP - VEH_W/2)  /* bottom -> top lane center */


typedef struct {
    int16_t x, y;    // Position
    int16_t w, h;    // Width and height
    int16_t vx, vy;  // Velocity (x and y components)
    uint8_t color;   // Color in RGB332
    uint8_t active;  // Is vehicle active?
    uint8_t collided; // Collision status
} Vehicle;

typedef struct {
    Vehicle cars[VEH_MAX];  // Array of vehicles
    uint8_t count;          // Number of active vehicles
    uint32_t spawn_cooldown; // Cooldown for spawning
} VehicleSystem;

/* System-level init (clear pool) */
void veh_sys_init(VehicleSystem* vs);

/* Per-car init (vx, vy in px/frame; RGB332 color) */

void veh_spawn_EW_left(VehicleSystem* vs);
void veh_spawn_EW_right(VehicleSystem* vs);
void veh_spawn_NS_top(VehicleSystem* vs);
void veh_spawn_NS_bottom(VehicleSystem* vs);
void veh_update_EW(VehicleSystem* vs, const Lights* L);
void veh_update_NS(VehicleSystem* vs, const Lights* L);

void veh_draw(const VehicleSystem* vs);
unsigned veh_count_active(const VehicleSystem* vs);  // Changed to unsigned
void veh_clear(VehicleSystem* vs);

#endif