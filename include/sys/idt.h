#ifndef MCK_SYS_IDT_H
#define MCK_SYS_IDT_H

#include "core.h"

#define MCK_IDT_ENTRIES 256

typedef void (*mck_isr_handler)(mck_u32 vector, unsigned long error_code);

typedef struct mck_idt_entry {
    mck_u16 offset_low;
    mck_u16 selector;
    mck_u8  zero;
    mck_u8  type_attr;
    mck_u16 offset_high;
} mck_idt_entry;

/* Initializes the IDT table and clears all registered ISR handlers. */
void       mck_idt_init(mck_idt_entry *entries, mck_u32 count);

/* Encodes an interrupt gate entry at the specified vector index. */
mck_result mck_idt_set_gate(mck_idt_entry *entries, mck_u32 count,
                            mck_u8 vector, unsigned long handler_addr,
                            mck_u16 selector, mck_u8 type_attr);

/* Registers a C-level handler for the given interrupt vector. */
mck_result mck_idt_register_handler(mck_u8 vector, mck_isr_handler handler);

/* Dispatches an interrupt vector to its registered C handler. */
void       mck_idt_dispatch(mck_u32 vector, unsigned long error_code);

#endif
