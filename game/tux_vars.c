/* The definitions of the global variables of tux.h and vec.h, which
 * declare them `extern`: one copy for every module of the program.
 * Included once, by a `:prelude.c`. */

float    tx_game_time;
long     tg_tick;
TcCamera tg_cam;
int      tg_foremost;
float    tg_sec_w, tg_sec_h;
float    tg_speed = 1.0f;
float    tg_dt;
TrRandom tg_grand;
int      tg_grand_ready;
TrRandom tg_rand;
TgLook*  tg_looks;
int      tg_looks_n, tg_looks_cap;
