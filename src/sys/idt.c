#include "sys/idt.h"

static mck_isr_handler g_handlers[MCK_IDT_ENTRIES];

void mck_idt_init(mck_idt_entry *entries, mck_u32 count) {
    mck_u32 i;
    for (i = 0; i < MCK_IDT_ENTRIES; ++i) {
        g_handlers[i] = 0;
    }
    if (!entries) return;
    for (i = 0; i < count; ++i) {
        entries[i].offset_low = 0;
        entries[i].selector = 0;
        entries[i].zero = 0;
        entries[i].type_attr = 0;
        entries[i].offset_high = 0;
    }
}

mck_result mck_idt_set_gate(mck_idt_entry *entries, mck_u32 count,
                            mck_u8 vector, unsigned long handler_addr,
                            mck_u16 selector, mck_u8 type_attr) {
    if (!entries || (mck_u32)vector >= count) {
        return MCK_INVALID_ARGUMENT;
    }
    entries[vector].offset_low = (mck_u16)(handler_addr & 0xFFFFUL);
    entries[vector].selector = selector;
    entries[vector].zero = 0;
    entries[vector].type_attr = type_attr;
    entries[vector].offset_high = (mck_u16)((handler_addr >> 16) & 0xFFFFUL);
    return MCK_OK;
}

mck_result mck_idt_register_handler(mck_u8 vector, mck_isr_handler handler) {
    if (!handler) {
        return MCK_INVALID_ARGUMENT;
    }
    g_handlers[vector] = handler;
    return MCK_OK;
}

void mck_idt_dispatch(mck_u32 vector, unsigned long error_code) {
    if (vector < MCK_IDT_ENTRIES && g_handlers[vector]) {
        g_handlers[vector](vector, error_code);
    }
}
