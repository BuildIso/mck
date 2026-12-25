# Architecture & Memory Map

`mck` (**Minimal Core Kit**) is organized into strictly layered, freestanding C89 subsystems so that lower layers never depend on higher layers.

---

## 1. Layered Architecture

1. **Core Layer (`core.h`, `src/core/`)**
   - Defines fixed-size integer types (`mck_u8`, `mck_u16`, `mck_u32`), `mck_result` status codes, and the global logging callback (`core_set_logger`, `core_log`).
2. **Utility & Data Structure Layer (`utils/`, `buffer/`, `bit/`, `table/`, `event/`, `crypto/`)**
   - Pure freestanding algorithms with zero hardware dependencies: memory operations, safe string helpers, fixed lists, ring buffers, bitsets, hash tables, event queues, and IEEE 802.3 CRC32.
3. **Memory Management Layer (`mm/`)**
   - **PMM (`mm/pmm.c`)**: Bitmap-based 4KB physical page frame allocator.
   - **VMM (`mm/vmm.c`)**: Portable 2-level page table manager (1024 entries per level).
   - **Bump / Heap / Free-List (`mm/mm.c`, `mm/heap.c`, `mm/freelist.c`)**: Linear, aligned, and coalescing `alloc`/`free` allocators over caller-provided buffers.
4. **CPU & Interrupt Layer (`sys/gdt.c`, `sys/idt.c`, `sys/pic.c`, `sys/pit.c`, `boot/multiboot2.c`)**
   - Flat GDT descriptor builder, 256-vector IDT/ISR dispatch table, 8259 PIC controller, 8253/8254 PIT timer, and Multiboot2 tag parser.
5. **Kernel Services Layer (`sys/sched.c`, `sys/spinlock.c`, `sys/ipc.c`, `sys/syscall.c`)**
   - Cooperative round-robin task scheduler, spinlock, fixed-size IPC message queue, and syscall dispatch table.
6. **Device & Driver Layer (`console/`, `drivers/`, `shell/`)**
   - VGA text console, UART16550 serial driver, PS/2 Set 1 keyboard scancode decoder, CMOS RTC clock, PCI configuration reader, and minimal command shell registry.

---

## 2. Recommended Boot Sequence

When integrating `mck` into a kernel, initialize subsystems in this exact order:

1. **Core & Early Output**: Call `core_init()`, initialize UART16550 (`0x3F8`) or VGA (`0xB8000`), and attach your logger with `core_set_logger()`.
2. **Bootloader Info**: Validate Multiboot2 magic with `mck_mb2_check_magic(magic)` and locate the memory map tag (`MCK_MB2_TAG_MMAP`).
3. **CPU Tables**: Populate the flat GDT (`mck_gdt_init_flat`) and load it with `lgdt`. Initialize the IDT (`mck_idt_init`) and load it with `lidt`.
4. **Memory**: Initialize `mck_pmm` with all pages marked used, then call `mck_pmm_mark_free` for each usable RAM page. Initialize `mck_vmm` and `mck_freelist` if needed.
5. **Interrupts & Timer**: Remap the 8259 PIC (`mck_pic_remap(0x20, 0x28)`), configure the PIT (`mck_pit_init(100)`), register the IRQ 0 handler (`mck_idt_register_handler(32, ...)`), unmask IRQ 0 (`mck_pic_unmask(0)`), and execute `sti`.
6. **Services & Shell**: Initialize `mck_sched_init()`, `mck_syscall_init()`, `mck_ipc_init()`, `mck_ps2_init()`, and `mck_shell_init()`.
7. **Drivers & Modules**: Register your drivers/modules and run `drivers_init_all()` and `modules_init_all()`.

---

## 3. Typical x86 / x86_64 Physical Memory Map

| Address Range | Typical Usage | PMM Status |
| --- | --- | --- |
| `0x00000000 – 0x0009FFFF` | Low conventional memory / BIOS data | Reserved (used) |
| `0x000A0000 – 0x000FFFFF` | VGA video memory (`0xB8000`) & BIOS ROM | Reserved (used) |
| `0x00100000 – kernel_end` | Kernel image (`.text`, `.rodata`, `.data`, `.bss`) | Reserved (used) |
| `kernel_end – ram_end` | Usable physical RAM reported by bootloader | Free (`mck_pmm_mark_free`) |
