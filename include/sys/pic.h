#ifndef MCK_SYS_PIC_H
#define MCK_SYS_PIC_H

#include "core.h"

/* Remaps the master and slave 8259 PICs to the given interrupt vector offsets. */
void mck_pic_remap(mck_u8 offset1, mck_u8 offset2);

/* Sends End-of-Interrupt (EOI) for the given IRQ line (0-15). */
void mck_pic_eoi(mck_u8 irq);

/* Masks (disables) the specified IRQ line (0-15). */
void mck_pic_mask(mck_u8 irq);

/* Unmasks (enables) the specified IRQ line (0-15). */
void mck_pic_unmask(mck_u8 irq);

#endif
