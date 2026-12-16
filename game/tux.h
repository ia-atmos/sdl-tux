/* The C side of the game: the two generators of random numbers of the
 * original (game/random.h), seeded once. The game itself is Atmos
 * (game/*.atm). The names have the prefix `tg_`.
 *
 * Class of this C (PORTS.md, section 6): numeric fidelity, a std::mt19937
 * and the distributions of libstdc++, bit for bit. */

#ifndef TG_TUX_H
#define TG_TUX_H

#include <stdio.h>
#include <stdlib.h>
#include "random.h"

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

#endif
