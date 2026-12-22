#ifndef MCK_SYS_PIT_H
#define MCK_SYS_PIT_H

#include "core.h"

/* Configures the 8253/8254 PIT channel 0 to fire at the requested frequency in Hz. */
void mck_pit_init(mck_u32 frequency_hz);

#endif
