/* The camera, as the C sees it: its translation and the size of the
 * screen, which game/camera.atm (`Camera`) gives after each change. The
 * drawing, what is on the screen, and the trace read them. */

#ifndef TC_CAMERA_H
#define TC_CAMERA_H

#include "player.h"

typedef struct TcCamera {
    TxVec screen_size;          /* m_screen_size (SCREEN_WIDTH, SCREEN_HEIGHT) */
    TxVec translation;          /* m_translation */
} TcCamera;

#endif
