# Interrupts & Exceptions Guide

This guide explains how to configure x86/x86_64 CPU descriptor tables, hardware interrupts, and timer ticks using `mck`.

---

## 1. Global Descriptor Table (GDT)

The GDT defines memory segments and privilege levels (Ring 0 kernel vs. Ring 3 userland).

```c
static mck_gdt_entry gdt[5];

void init_gdt(void) {
    mck_gdt_init_flat(gdt, 5);
    /* Load GDTR with assembly lgdt and reload segment registers */
}
```

| Index | Selector | Role | Access Byte |
| --- | --- | --- | --- |
| 0 | `0x00` | Null descriptor | `0x00` |
| 1 | `0x08` | Kernel code (Ring 0) | `0x9A` |
| 2 | `0x10` | Kernel data (Ring 0) | `0x92` |
| 3 | `0x18` | User code (Ring 3) | `0xFA` |
| 4 | `0x20` | User data (Ring 3) | `0xF2` |

---

## 2. Interrupt Descriptor Table (IDT)

The IDT maps interrupt vectors `0–255` to handler addresses:
- **Vectors `0–31` (`0x00–0x1F`)**: CPU exceptions (Divide-by-Zero, Page Fault, General Protection Fault, Double Fault).
- **Vectors `32–47` (`0x20–0x2F`)**: Hardware IRQs (after remapping the 8259 PIC).
- **Vectors `48–255`**: Software interrupts / syscalls (commonly `0x80`).

```c
static mck_idt_entry idt[MCK_IDT_ENTRIES];

static void irq0_timer(mck_u32 vector, unsigned long error_code) {
    (void)vector;
    (void)error_code;
    mck_sched_tick();
    mck_pic_eoi(0);
}

void init_idt(void) {
    mck_idt_init(idt, MCK_IDT_ENTRIES);
    mck_idt_set_gate(idt, MCK_IDT_ENTRIES, 32, (unsigned long)irq0_stub, 0x08, 0x8E);
    mck_idt_register_handler(32, irq0_timer);
    /* Load IDTR with assembly lidt */
}
```

---

## 3. Remapping the 8259 PIC

By default, the BIOS maps IRQ 0–7 to vectors `0x08–0x0F`, which **collides** with CPU exceptions (such as Double Fault and General Protection Fault). Always remap the PICs before calling `sti`:

```c
mck_pic_remap(0x20, 0x28);
mck_pic_unmask(0); /* Timer (IRQ 0) */
mck_pic_unmask(1); /* Keyboard (IRQ 1) */
```

Always call `mck_pic_eoi(irq)` at the end of every hardware IRQ handler, or the PIC will block further interrupts on that line.

---

## 4. Configuring the 8253/8254 PIT Timer

The Programmable Interval Timer (PIT) runs at a base frequency of `1,193,182 Hz`. Call `mck_pit_init(hz)` to configure channel 0:

```c
mck_pit_init(100); /* 100 Hz = 10 ms tick interval */
```
