/* The definitions of the global variables of tux.h, which declares them
 * `extern`: one copy for every module of the program. Included once, by a
 * `:prelude.c`. */

float    tx_game_time;
long     tg_tick;
float    tg_speed = 1.0f;
float    tg_dt;
TrRandom tg_grand;
int      tg_grand_ready;
TrRandom tg_rand;
