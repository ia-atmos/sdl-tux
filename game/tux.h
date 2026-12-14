/* The C side of the game: the random numbers of the original
 * (game/random.h), seeded once, and the time of the steps, which the
 * scripts read too. The game itself is Atmos (game/*.atm). Everything
 * here has the prefix `tg_`. */

#ifndef TG_TUX_H
#define TG_TUX_H

#include <stdio.h>
#include <stdlib.h>
#include "random.h"

extern long     tg_tick;
extern float    tx_game_time;  /* g_game_time */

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

/* A logical step begins: its time (the input arrives after it). */
static void tg_step_begin (void) {
    tg_dt = (1.0f / (1000.0f / 15.0f)) * tg_speed * 1.f;
    tx_game_time += tg_dt;
    tg_tick++;
}

#endif
