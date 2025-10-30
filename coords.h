// Contributed jointly by Sami El Essawi and Hamam Khalouf.
#ifndef COORDS_H
#define COORDS_H

/* ===== Centralized screen-space coordinates for the junction =====
 * Resolution expected: 320x240 (RES_X, RES_Y).
 */

// Intersection center (from user)
#define STOP_X 160
#define STOP_Y 120

/* Lane centerlines at the stop line (cars aim to these) */
#define LANE_EW_Y (STOP_Y)   /* horizontal road center Y */
#define LANE_NS_X (STOP_X)   /* vertical road center X   */

/* ---- Traffic light marker squares ----
 * Coordinates are the TOP-LEFT corner of a 4x4 square we draw for each lamp.
 * Defaults assume lamps are painted near the ends of the cross on the background.
 */
#define LIGHT_EW_TOP_X     (STOP_X - 2)
#define LIGHT_EW_TOP_Y     (STOP_Y - 9)
#define LIGHT_EW_BOTTOM_X  (STOP_X - 2)
#define LIGHT_EW_BOTTOM_Y  (STOP_Y + 5)

#define LIGHT_NS_LEFT_X    (STOP_X - 9)
#define LIGHT_NS_LEFT_Y    (STOP_Y - 2)
#define LIGHT_NS_RIGHT_X   (STOP_X + 5)
#define LIGHT_NS_RIGHT_Y   (STOP_Y - 2)

/* ---- Vehicle spawn positions ----
 * Vehicles spawn just off-screen on their lane centerlines by default.
 * Tweak the margins if you want them to enter earlier/later.
 */
#ifndef RES_X
#define RES_X 320
#endif
#ifndef RES_Y
#define RES_Y 240
#endif

#define SPAWN_MARGIN  12  /* how far off-screen to start */

#define SPAWN_LEFT_X    (-SPAWN_MARGIN)
#define SPAWN_RIGHT_X   (RES_X + SPAWN_MARGIN)
#define SPAWN_TOP_Y     (-SPAWN_MARGIN)
#define SPAWN_BOTTOM_Y  (RES_Y + SPAWN_MARGIN)

/* Derived default spawn centers on the lane axes */
#define SPAWN_EW_L2R_X   (SPAWN_LEFT_X)
#define SPAWN_EW_L2R_Y   (LANE_EW_Y)

#define SPAWN_EW_R2L_X   (SPAWN_RIGHT_X)
#define SPAWN_EW_R2L_Y   (LANE_EW_Y)

#define SPAWN_NS_T2B_X   (LANE_NS_X)
#define SPAWN_NS_T2B_Y   (SPAWN_TOP_Y)

#define SPAWN_NS_B2T_X   (LANE_NS_X)
#define SPAWN_NS_B2T_Y   (SPAWN_BOTTOM_Y)

/* ---- Stop thresholds (bumper reaches this line at red) ---- */
#define STOPLINE_X (STOP_X)
#define STOPLINE_Y (STOP_Y)

#endif /* COORDS_H */
