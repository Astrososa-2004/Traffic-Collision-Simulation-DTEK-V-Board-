// Contributed by Sami El Essawi: implemented vehicle logic, collision detection, and main control.
/* vehicle.c — manual-only lights; lane-centered spawns; split stop lines;
   front-to-back following; no stuck-on-green; despawn on collision. */

#include "platform.h"   /* RES_X, RES_Y if defined here */
#include "vga.h"        /* vga_fillrect */
#include "world.h"      /* STOP_X/STOP_Y or WORLD_STOP_X/Y */
#include "vehicle.h"    /* Vehicle, VehicleSystem, VEH_MAX, Lights */

/* ----------------------- first-free allocator --------------------------- */
static int alloc_slot(VehicleSystem* vs) {
    int i;
    for (i = 0; i < VEH_MAX; ++i) if (!vs->cars[i].active) return i;
    return -1;
}

/* =================== Tunables ==================== */

/* distance from crosshair to each lane centerline */
#ifndef LANE_HALF_GAP
#define LANE_HALF_GAP 12
#endif

/* back off each queue from exact center (px) so opposing queues don't touch */
#ifndef STOP_BACKOFF
#define STOP_BACKOFF 12
#endif

/* following behavior (px) */
#ifndef CAR_SAFE_GAP
#define CAR_SAFE_GAP 14
#endif
#ifndef BRAKE_DISTANCE
#define BRAKE_DISTANCE 28
#endif

#ifndef WORLD_STOP_X
# ifdef STOP_X
#  define WORLD_STOP_X STOP_X
# else
#  define WORLD_STOP_X 160
# endif
#endif
#ifndef WORLD_STOP_Y
# ifdef STOP_Y
#  define WORLD_STOP_Y STOP_Y
# else
#  define WORLD_STOP_Y 120
# endif
#endif

/* Lane centerlines (geometric centers) */
#define LANE_EW_Y_L2R (WORLD_STOP_Y + LANE_HALF_GAP)  /* left  -> right lane */
#define LANE_EW_Y_R2L (WORLD_STOP_Y - LANE_HALF_GAP)  /* right -> left lane */
#define LANE_NS_X_T2B (WORLD_STOP_X + LANE_HALF_GAP)  /* top   -> bottom lane */
#define LANE_NS_X_B2T (WORLD_STOP_X - LANE_HALF_GAP)  /* bottom-> top   lane */

/* Stop-line targets (front bumper should meet these) */
#define STOP_EW_L2R (WORLD_STOP_X - STOP_BACKOFF)
#define STOP_EW_R2L (WORLD_STOP_X + STOP_BACKOFF)
#define STOP_NS_T2B (WORLD_STOP_Y - STOP_BACKOFF)
#define STOP_NS_B2T (WORLD_STOP_Y + STOP_BACKOFF)

/* ============================ safe defaults ============================= */
/* Only fill fields if your game hasn't set them — we won't overwrite. */
static inline void ensure_visible_defaults(Vehicle *c) {
    if (c->vx == 0 && c->vy == 0) {
        if (c->x <= 0)          c->vx = +2;
        else if (c->x >= RES_X) c->vx = -2;
        else if (c->y <= 0)     c->vy = +2;
        else                    c->vy = -2;
    }
    if (c->w <= 0 || c->h <= 0) {
        if (c->vx != 0) { c->w = 8; c->h = 4; }   /* horizontal */
        else             { c->w = 4; c->h = 8; }  /* vertical   */
    }
    if (c->color == 0x00) c->color = 0xE7;        /* visible yellow RGB332 */
}

/* =========================== geometry helpers =========================== */
/* distance from FRONT bumper to stop line (>=0 ahead, <=0 at/past) */
static inline int dist_to_stop_ew(const Vehicle* c) {
    if (c->vx > 0) { int front = c->x + c->w; return STOP_EW_L2R - front; }  /* L->R */
    else           { int front = c->x;       return front - STOP_EW_R2L; }    /* R->L */
}
static inline int dist_to_stop_ns(const Vehicle* c) {
    if (c->vy > 0) { int front = c->y + c->h; return STOP_NS_T2B - front; }  /* T->B */
    else           { int front = c->y;        return front - STOP_NS_B2T; }   /* B->T */
}

/* follower speed cap helper (cap is non-negative "available space") */
static inline int clamp_forward_cap(int v, int cap){
    if (cap < 0) cap = 0;
    if (v >= 0) { if (v >  cap) v =  cap; }
    else        { if (-v > cap) v = -cap; }
    return v;
}

/* progress metric (front-most first) for sorting */
static inline int progress_EW(const Vehicle* v){
    return (v->vx > 0) ? (v->x + v->w) : -(v->x);
}
static inline int progress_NS(const Vehicle* v){
    return (v->vy > 0) ? (v->y + v->h) : -(v->y);
}

/* insertion sort of indices by progress (descending = front-most first) */
static void sort_ids_desc_by_progress_EW(const Vehicle* cars, int *ids, int n){
    int i;
    for (i = 1; i < n; ++i){
        int key = ids[i], j = i - 1;
        int key_p = progress_EW(&cars[key]);
        while (j >= 0 && progress_EW(&cars[ids[j]]) < key_p){ ids[j+1] = ids[j]; --j; }
        ids[j+1] = key;
    }
}
static void sort_ids_desc_by_progress_NS(const Vehicle* cars, int *ids, int n){
    int i;
    for (i = 1; i < n; ++i){
        int key = ids[i], j = i - 1;
        int key_p = progress_NS(&cars[key]);
        while (j >= 0 && progress_NS(&cars[ids[j]]) < key_p){ ids[j+1] = ids[j]; --j; }
        ids[j+1] = key;
    }
}

/* ================================ spawns =================================
   We DO NOT overwrite your size/color if already set. */
void veh_spawn_EW_left(VehicleSystem* vs) {
    int s = alloc_slot(vs); if (s < 0) return;
    Vehicle* c = &vs->cars[s];
    c->active = 1;
    c->x = (c->w > 0 ? -c->w : -8);
    c->y = LANE_EW_Y_L2R - ((c->h > 0 ? c->h : 4) >> 1);
    if (c->vx == 0 && c->vy == 0) c->vx = +2;
    ensure_visible_defaults(c);
}
void veh_spawn_EW_right(VehicleSystem* vs) {
    int s = alloc_slot(vs); if (s < 0) return;
    Vehicle* c = &vs->cars[s];
    c->active = 1;
    c->x = RES_X;
    c->y = LANE_EW_Y_R2L - ((c->h > 0 ? c->h : 4) >> 1);
    if (c->vx == 0 && c->vy == 0) c->vx = -2;
    ensure_visible_defaults(c);
}
void veh_spawn_NS_top(VehicleSystem* vs) {
    int s = alloc_slot(vs); if (s < 0) return;
    Vehicle* c = &vs->cars[s];
    c->active = 1;
    c->x = LANE_NS_X_T2B - ((c->w > 0 ? c->w : 4) >> 1);
    c->y = (c->h > 0 ? -c->h : -8);
    if (c->vx == 0 && c->vy == 0) c->vy = +2;
    ensure_visible_defaults(c);
}
void veh_spawn_NS_bottom(VehicleSystem* vs) {
    int s = alloc_slot(vs); if (s < 0) return;
    Vehicle* c = &vs->cars[s];
    c->active = 1;
    c->x = LANE_NS_X_B2T - ((c->w > 0 ? c->w : 4) >> 1);
    c->y = RES_Y;
    if (c->vx == 0 && c->vy == 0) c->vy = -2;
    ensure_visible_defaults(c);
}

/* ============================== updates =================================
   Manual-only: we only READ L->ew / L->ns. No auto phase logic here.
   IMPORTANT: do NOT write back the braked v to c->vx/c->vy, so cars move again on green.
   Also: despawn any collided car immediately. */

void veh_update_EW(VehicleSystem* vs, const Lights* L)
{
    int ids_pos[VEH_MAX], np = 0;  /* L->R (vx>0) */
    int ids_neg[VEH_MAX], nn = 0;  /* R->L (vx<0) */
    int i;

    /* collect EW cars per direction */
    for (i = 0; i < VEH_MAX; ++i){
        if (!vs->cars[i].active) continue;
        if (vs->cars[i].collided) { vs->cars[i].active = 0; continue; } /* remove crashed */
        if (vs->cars[i].vy != 0)  continue;  /* EW have vy==0 */
        if (vs->cars[i].vx > 0) ids_pos[np++] = i; else ids_neg[nn++] = i;
    }

    if (np > 1) sort_ids_desc_by_progress_EW(vs->cars, ids_pos, np);
    if (nn > 1) sort_ids_desc_by_progress_EW(vs->cars, ids_neg, nn);

    /* ----- L -> R lane ----- */
    {
        const Vehicle *leader = 0; /* the one ahead (already updated this frame) */
        for (i = 0; i < np; ++i){
            Vehicle *c = &vs->cars[ids_pos[i]];
            int v = c->vx;   /* use nominal speed; don't write back braked value */

            if (L->ew == L_RED){
                int d = dist_to_stop_ew(c);
                if (d <= 0) v = 0;
                else v = clamp_forward_cap(v, d - CAR_SAFE_GAP);
            }
            if (leader){
                int avail = (leader->x) - (c->x + c->w) - CAR_SAFE_GAP;
                v = clamp_forward_cap(v, avail);
            }
            c->x += v;
            leader = c;

            if (c->x < -c->w || c->x > RES_X) c->active = 0;
        }
    }

    /* ----- R -> L lane ----- */
    {
        const Vehicle *leader = 0;
        for (i = 0; i < nn; ++i){
            Vehicle *c = &vs->cars[ids_neg[i]];
            int v = c->vx;   /* negative nominal speed */

            if (L->ew == L_RED){
                int d = dist_to_stop_ew(c);
                if (d <= 0) v = 0;
                else v = clamp_forward_cap(v, d - CAR_SAFE_GAP);
            }
            if (leader){
                int avail = (c->x) - (leader->x + leader->w) - CAR_SAFE_GAP;
                v = clamp_forward_cap(v, avail);
            }
            c->x += v;
            leader = c;

            if (c->x < -c->w || c->x > RES_X) c->active = 0;
        }
    }
}

void veh_update_NS(VehicleSystem* vs, const Lights* L)
{
    int ids_pos[VEH_MAX], np = 0;  /* T->B (vy>0) */
    int ids_neg[VEH_MAX], nn = 0;  /* B->T (vy<0) */
    int i;

    /* collect NS cars per direction */
    for (i = 0; i < VEH_MAX; ++i){
        if (!vs->cars[i].active) continue;
        if (vs->cars[i].collided) { vs->cars[i].active = 0; continue; } /* remove crashed */
        if (vs->cars[i].vx != 0)  continue;  /* NS have vx==0 */
        if (vs->cars[i].vy > 0) ids_pos[np++] = i; else ids_neg[nn++] = i;
    }

    if (np > 1) sort_ids_desc_by_progress_NS(vs->cars, ids_pos, np);
    if (nn > 1) sort_ids_desc_by_progress_NS(vs->cars, ids_neg, nn);

    /* ----- T -> B lane ----- */
    {
        const Vehicle *leader = 0;
        for (i = 0; i < np; ++i){
            Vehicle *c = &vs->cars[ids_pos[i]];
            int v = c->vy;   /* nominal speed; don't write back braked value */

            if (L->ns == L_RED){
                int d = dist_to_stop_ns(c);
                if (d <= 0) v = 0;
                else v = clamp_forward_cap(v, d - CAR_SAFE_GAP);
            }
            if (leader){
                int avail = (leader->y) - (c->y + c->h) - CAR_SAFE_GAP;
                v = clamp_forward_cap(v, avail);
            }
            c->y += v;
            leader = c;

            if (c->y < -c->h || c->y > RES_Y) c->active = 0;
        }
    }

    /* ----- B -> T lane ----- */
    {
        const Vehicle *leader = 0;
        for (i = 0; i < nn; ++i){
            Vehicle *c = &vs->cars[ids_neg[i]];
            int v = c->vy;   /* negative nominal speed */

            if (L->ns == L_RED){
                int d = dist_to_stop_ns(c);
                if (d <= 0) v = 0;
                else v = clamp_forward_cap(v, d - CAR_SAFE_GAP);
            }
            if (leader){
                int avail = (c->y) - (leader->y + leader->h) - CAR_SAFE_GAP;
                v = clamp_forward_cap(v, avail);
            }
            c->y += v;
            leader = c;

            if (c->y < -c->h || c->y > RES_Y) c->active = 0;
        }
    }
}

/* ============================== rendering =============================== */
static inline void draw_car(const Vehicle* c) {
    int w = c->w, h = c->h;
    if (w < 1)  w = 1;  else if (w > 32) w = 32;
    if (h < 1)  h = 1;  else if (h > 32) h = 32;
    vga_fillrect(c->x, c->y, w, h, c->color);
}

void veh_draw(const VehicleSystem* vs) {
    int i;
    for (i = 0; i < VEH_MAX; ++i) {
        const Vehicle* c = &vs->cars[i];
        if (!c->active) continue;
        draw_car(c);
    }
}

/* =============================== utilities ============================== */
void veh_sys_init(VehicleSystem* vs) {
    int i;
    for (i = 0; i < VEH_MAX; ++i) {
        Vehicle* c = &vs->cars[i];
        c->active = 0;
        c->collided = 0;
        c->x = c->y = 0;
        c->vx = c->vy = 0;
        /* leave size/color at 0 so ensure_visible_defaults can set them on spawn
           if your game hasn't already set them. */
        c->w = 0; c->h = 0; c->color = 0;
    }
}

/* per-car init (kept if your header declares it) */
void veh_init(Vehicle *c, int vx, int vy, unsigned char color) {
    c->active = 1;
    c->collided = 0;
    c->vx = vx; c->vy = vy;
    if (c->w <= 0 || c->h <= 0) {
        if (vx != 0) { c->w = 8; c->h = 4; } else { c->w = 4; c->h = 8; }
    }
    if (color) c->color = color;
}

/* used by HUD / main */
unsigned veh_count_active(const VehicleSystem* vs) {
    unsigned n = 0; int i;
    for (i = 0; i < VEH_MAX; ++i) if (vs->cars[i].active) ++n;
    return n;
}
