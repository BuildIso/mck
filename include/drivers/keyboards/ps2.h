#ifndef MCK_DRIVERS_KEYBOARDS_PS2_H
#define MCK_DRIVERS_KEYBOARDS_PS2_H

#include "core.h"

typedef struct mck_ps2_state {
    int shift;
    int caps_lock;
} mck_ps2_state;

/* Resets the PS/2 keyboard modifier state. */
void mck_ps2_init(mck_ps2_state *state);

/* Decodes a PS/2 Set 1 scancode into an ASCII character, or 0 if non-printable/release. */
char mck_ps2_decode(mck_ps2_state *state, mck_u8 scancode);

#endif
