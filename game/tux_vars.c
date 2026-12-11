/* The definitions of the global variables of player.h, camera.h, tux.h, which declare
 * them `extern`: one copy for every module of the program. Included
 * once, by a `:prelude.c`. */

float tx_game_time;


TxSector     tg_sec;
TxPlayer     tg_tux;
long         tg_tick;
TcCamera     tg_cam;
int          tg_trace_camera;
uint8_t*     tg_objtile;
TxObj** tg_objs;
int     tg_objs_n;
int     tg_objs_cap;
AVal    tg_dispatch;
AStatus tg_cb_st;
float tg_speed = 1.0f;
float tg_dt;
int*    tg_kinds;
uint32_t* tg_bg_uid;
char    (*tg_bg_cls)[24];
int*      tg_bg_state;
uint8_t*  tg_bg_left;
int*      tg_bg_slope;
uint8_t*  tg_bg_portable;
int       tg_bg_cap;
TxPhysic* tg_physs;
AVal    tg_solid;
AVal    tg_pl_solid, tg_pl_tile, tg_pl_coll;
AVal tg_tile;
TrRandom tg_grand;
int      tg_grand_ready;
TrRandom tg_rand;
TgLook* tg_looks;
int     tg_looks_n, tg_looks_cap;
FILE*     tg_trace_out;
int       tg_trace_objs;
int       tg_foremost;
int   tg_near_n;
int   tg_near_id[TG_NEAR_MAX];
float tg_near_ax[TG_NEAR_MAX], tg_near_ay[TG_NEAR_MAX], tg_near_d[TG_NEAR_MAX];
int tg_conv_map, tg_conv_x, tg_conv_y;
float tg_conv_px, tg_conv_py;
