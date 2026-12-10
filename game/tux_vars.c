/* The definitions of the global variables of player.h, camera.h, tux.h, which declare
 * them `extern`: one copy for every module of the program. Included
 * once, by a `:prelude.c`. */

float tx_game_time;

TxVec tc_last_player_pos;
int   tc_last_player_pos_init = 0;

TxSector     tg_sec;
TxPlayer     tg_tux;
TxController tg_ctl;
TxPlayerHost tg_host;
long         tg_tick;
TcCamera     tg_cam;
void (*tg_extra_hooks) (TxPlayerHost* h);
int          tg_trace_camera;
uint8_t*     tg_objtile;
TxObj** tg_objs;
int     tg_objs_n;
int     tg_objs_cap;
AVal    tg_dispatch;
AStatus tg_cb_st;
float tg_speed = 1.0f;
float tg_dt;
TxController tg_end_ctl;
TxTimer      tg_end_timer;
float        tg_end_last_x;
int          tg_end_stopped;
AVal tg_sequence;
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
AVal    tg_trigger;
AVal tg_tile;
TrRandom tg_grand;
int      tg_grand_ready;
TrRandom tg_rand;
TgLook* tg_looks;
int     tg_looks_n, tg_looks_cap;
FILE*     tg_trace_out;
int       tg_trace_objs;
int       tg_foremost;
AVal tg_portable_cb;
int   tg_near_n;
int   tg_near_id[TG_NEAR_MAX];
float tg_near_ax[TG_NEAR_MAX], tg_near_ay[TG_NEAR_MAX], tg_near_d[TG_NEAR_MAX];
int tg_conv_map, tg_conv_x, tg_conv_y;
float tg_conv_px, tg_conv_py;
