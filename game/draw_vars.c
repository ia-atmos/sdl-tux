/* The definitions of the global variables of tuxdraw.h, draw.h, which declare
 * them `extern`: one copy for every module of the program. Included
 * once, by a `:prelude.c`. */

TsData   tp_data;
TsSprite tp_sprite;
int      tp_ready;
int      tp_layer_dying;
int      tp_layer;
int      tp_visible;
float    tp_x, tp_y;

TdFrame* td_frames;
int      td_frames_n, td_frames_cap;
TdTile*  td_tiles;
int      td_tiles_n;
uint8_t* td_used;
AVal*    td_imgs;
int      td_imgs_n;
TdMap*      td_maps;      int td_maps_n, td_maps_cap;
TdGradient* td_grads;     int td_grads_n, td_grads_cap;
TdBackground* td_bgs;     int td_bgs_n, td_bgs_cap;
TdItem*     td_items;     int td_items_n, td_items_cap;
TdItem*     td_sorted;    int td_sorted_cap;
int         td_order;
TdSprite* td_sprs; int td_sprs_n, td_sprs_cap;
TdLook* td_looks; int td_looks_cap;
int     td_looks_level;
