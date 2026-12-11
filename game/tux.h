/* The C side of the game: what the drawing (game/draw.h) and the scripts
 * read, and what stays native: the time of the steps, the random numbers
 * of the original, the looks of the objects, and the camera as the
 * drawing sees it. The game itself is Atmos (game/*.atm). Everything here
 * has the prefix `tg_`. */

#ifndef TG_TUX_H
#define TG_TUX_H

#include <stdio.h>
#include "vec.h"
#include "camera.h"
#include "random.h"

extern long     tg_tick;
extern TcCamera tg_cam;
extern int      tg_foremost;  /* Sector::get_foremost_opaque_layer, from the view */
extern float    tg_sec_w, tg_sec_h;  /* the size of the sector, for the drawing */

/* `ScreenManager::m_speed`: 0.5 in the end sequence. The length of a
 * step is `seconds_per_step * m_speed * speed_multiplier`. */
extern float tg_speed;
extern float tg_dt;

/* `graphicsRandom`: seeded once, at the start of the game, with
 * TUX_GSEED, or else with the time, as the original. */
extern TrRandom tg_grand;
extern int      tg_grand_ready;

/* `gameRandom`: seeded once, at the start of the game, with TUX_SEED
 * (the random seed of the configuration), or else with the time. */
extern TrRandom tg_rand;

static void tg_grand_init (void) {
    if (!tg_grand_ready) {
        const char* v = getenv("TUX_GSEED");
        tr_seed(&tg_grand, v ? atoi(v) : 0);
        v = getenv("TUX_SEED");
        tr_seed(&tg_rand, v ? atoi(v) : 0);
        tg_grand_ready = 1;
    }
}

/* The looks of the objects: what the view draws of each one, a sprite
 * at a position. The objects that are tasks in Atmos keep their looks
 * here, by index, in the order in which they are created; the view, if
 * any, binds each new look to the data of its sprite, and draws the
 * looks that are alive (game/draw.h). With no view, they are only kept. */
typedef struct TgLook {
    char  sprite[96];
    char  action[32];
    int   changed;                  /* the action changed */
    int   loops;                    /* the loops of that action (-1: forever) */
    float x, y, angle, alpha;
    int   layer;
    int   alive;
    int   hidden;                   /* not drawn (an inactive badguy) */
    int   vflip;                    /* drawn flipped upside down */
    float ty;                       /* added to the translation of the camera */
    float dx;                       /* added to the position (a shake) */
    float born;                     /* the game time of its creation */
} TgLook;
extern TgLook* tg_looks;
extern int     tg_looks_n, tg_looks_cap;

static int tg_look_new (const char* sprite, float x, float y, int layer) {
    if (tg_looks_n == tg_looks_cap) {
        tg_looks_cap = tg_looks_cap ? tg_looks_cap*2 : 256;
        tg_looks = realloc(tg_looks, tg_looks_cap * sizeof(TgLook));
    }
    TgLook* l = &tg_looks[tg_looks_n];
    memset(l, 0, sizeof(*l));
    snprintf(l->sprite, sizeof(l->sprite), "%s", sprite);
    l->x = x; l->y = y; l->layer = layer;
    l->alpha = 1;
    l->alive = 1;
    l->born = tx_game_time;
    return tg_looks_n++;
}
static void tg_look_action_loops (int i, const char* action, int loops) {
    snprintf(tg_looks[i].action, sizeof(tg_looks[i].action), "%s", action);
    tg_looks[i].changed = 1;
    tg_looks[i].loops = loops;
}
static void tg_look_action (int i, const char* action) {
    tg_look_action_loops(i, action, -1);
}
static void tg_look_del (int i) {
    tg_looks[i].alive = 0;
}

/* The tiles of a tilemap, from the vector of the level, which has runs:
 * `-5, 0` is five times the tile 0. */
static uint32_t* tg_tiles (AVal t, int n) {
    uint32_t* v = calloc(n, sizeof(uint32_t));
    AVal l = a_nil();
    a_len(&l, t);
    int len = (int) l.u.i;
    int i = 0;
    for (int k=0; k<len && i<n; k++) {
        int64_t x = a_tab_get(A_TAB_OF(t), a_int(k)).u.i;
        if (x < 0) {
            int64_t id = a_tab_get(A_TAB_OF(t), a_int(++k)).u.i;
            for (int64_t j=0; j<-x && i<n; j++) {
                v[i++] = (uint32_t) id;
            }
        } else {
            v[i++] = (uint32_t) x;
        }
    }
    return v;
}

/* A logical step begins: its time (the input arrives after it). */
static void tg_step_begin (void) {
    tg_dt = (1.0f / (1000.0f / 15.0f)) * tg_speed * 1.f;
    tx_game_time += tg_dt;
    tg_tick++;
}

#endif
