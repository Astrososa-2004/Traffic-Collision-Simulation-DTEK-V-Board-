// Contributed by Sami El Essawi: implemented vehicle logic, collision detection, and main control.
#ifndef COLLISION_H
#define COLLISION_H
#include <stdint.h>
#include "vehicle.h"  // Added to include VehicleSystem definition

int collision_mark_overlaps(VehicleSystem* sys);
int collision_mark_overlaps_dual(VehicleSystem* A, VehicleSystem* B);
void collision_draw_banner_if_any(uint32_t coll_total, uint8_t flash_on);

#endif