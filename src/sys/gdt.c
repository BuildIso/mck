#include "sys/gdt.h"

mck_result mck_gdt_set_entry(mck_gdt_entry *entries, mck_u32 count, mck_u32 index,
                             mck_u32 base, mck_u32 limit, mck_u8 access, mck_u8 gran) {
    if (!entries || index >= count) {
        return MCK_INVALID_ARGUMENT;
    }
    entries[index].base_low = (mck_u16)(base & 0xFFFFUL);
    entries[index].base_middle = (mck_u8)((base >> 16) & 0xFFUL);
    entries[index].base_high = (mck_u8)((base >> 24) & 0xFFUL);
    entries[index].limit_low = (mck_u16)(limit & 0xFFFFUL);
    entries[index].granularity = (mck_u8)(((limit >> 16) & 0x0FUL) | (gran & 0xF0U));
    entries[index].access = access;
    return MCK_OK;
}

mck_result mck_gdt_init_flat(mck_gdt_entry *entries, mck_u32 count) {
    if (!entries || count < 5) {
        return MCK_INVALID_ARGUMENT;
    }
    mck_gdt_set_entry(entries, count, 0, 0, 0, 0, 0);
    mck_gdt_set_entry(entries, count, 1, 0, 0xFFFFFFFFUL, 0x9A, 0xCF);
    mck_gdt_set_entry(entries, count, 2, 0, 0xFFFFFFFFUL, 0x92, 0xCF);
    mck_gdt_set_entry(entries, count, 3, 0, 0xFFFFFFFFUL, 0xFA, 0xCF);
    mck_gdt_set_entry(entries, count, 4, 0, 0xFFFFFFFFUL, 0xF2, 0xCF);
    return MCK_OK;
}
