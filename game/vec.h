/* The vectors and the rectangles that the drawing uses (game/draw.h,
 * game/sprite.h), in the 32-bit floats of SuperTux v0.7.0: `Vector` and
 * `Rectf`, which keeps its first corner and its size, so that its right
 * and bottom edges are computed at each read, as in the original. The
 * game itself has them in Atmos (game/rect.atm). */

#ifndef TX_VEC_H
#define TX_VEC_H

#include <math.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#if defined(__clang__)
#pragma STDC FP_CONTRACT OFF
#endif

typedef struct TxVec { float x, y; } TxVec;
typedef struct TxRect { float x1, y1, w, h; } TxRect;

static inline TxVec tx_vec (float x, float y) { TxVec v; v.x = x; v.y = y; return v; }
static inline TxVec tx_vec_add (TxVec a, TxVec b) { return tx_vec(a.x + b.x, a.y + b.y); }
static inline TxVec tx_vec_sub (TxVec a, TxVec b) { return tx_vec(a.x - b.x, a.y - b.y); }
static inline TxVec tx_vec_neg (TxVec a) { return tx_vec(-a.x, -a.y); }
static inline TxVec tx_vec_scale (TxVec v, float s) { return tx_vec(v.x * s, v.y * s); }

/* Rectf(x1, y1, x2, y2): m_size(x2 - x1, y2 - y1) */
static inline TxRect tx_rect (float x1, float y1, float x2, float y2) {
    TxRect r; r.x1 = x1; r.y1 = y1; r.w = x2 - x1; r.h = y2 - y1; return r;
}
static inline float tx_rect_left (const TxRect* r) { return r->x1; }
static inline float tx_rect_right (const TxRect* r) { return r->x1 + r->w; }
static inline float tx_rect_top (const TxRect* r) { return r->y1; }
static inline float tx_rect_bottom (const TxRect* r) { return r->y1 + r->h; }
static inline void tx_rect_move (TxRect* r, TxVec v) { r->x1 += v.x; r->y1 += v.y; }

/* std::min, std::max */
static inline int tx_mini (int a, int b) { return (b < a) ? b : a; }
static inline int tx_maxi (int a, int b) { return (a < b) ? b : a; }

/* g_game_time */
extern float tx_game_time;

#endif
