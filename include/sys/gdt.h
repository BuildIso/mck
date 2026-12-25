#ifndef MCK_SYS_GDT_H
#define MCK_SYS_GDT_H

#include "core.h"

typedef struct mck_gdt_entry {
    mck_u16 limit_low;
    mck_u16 base_low;
    mck_u8  base_middle;
    mck_u8  access;
    mck_u8  granularity;
    mck_u8  base_high;
} mck_gdt_entry;

/* Encodes a single 8-byte GDT descriptor entry. */
mck_result mck_gdt_set_entry(mck_gdt_entry *entries, mck_u32 count, mck_u32 index,
                             mck_u32 base, mck_u32 limit, mck_u8 access, mck_u8 gran);

/* Populates a standard 5-entry flat GDT (null, kernel code/data, user code/data). */
mck_result mck_gdt_init_flat(mck_gdt_entry *entries, mck_u32 count);

#endif
