/* The sprite of the player, which game/tuxdraw.atm drives (`Player::draw`
 * of SuperTux v0.7.0): its action, its layer, and whether it is drawn at
 * a frame. The names have the prefix `tp_`. */

#ifndef TP_TUXDRAW_H
#define TP_TUXDRAW_H

extern TsData   tp_data;  /* images/creatures/tux/tux.sprite */
extern TsSprite tp_sprite;
extern int      tp_ready;
extern int      tp_layer_dying;  /* Sector::get_foremost_opaque_layer() + 1 */

extern int      tp_layer;    /* the layer of the player, at this frame */
extern int      tp_visible;  /* the player is drawn at this frame */
extern float    tp_x, tp_y;  /* where */

#endif
