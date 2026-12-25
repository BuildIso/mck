# FAQ & Glossary

---

## 1. Frequently Asked Questions

### What is `mck`?
`mck` (**Minimal Core Kit**) is a freestanding C89 foundation kit for building operating systems. It provides ready-to-use memory allocators, CPU descriptor helpers, interrupt controllers, schedulers, IPC, boot parsers, drivers, and utility libraries so you don't have to write everything from scratch.

### Does `mck` require the C standard library (`libc`)?
No. All kernel modules compile with `-std=c89 -ffreestanding -nostdlib`. Only the hosted example in `src/main.c` includes `<stdio.h>`.

### Can I use only a few modules instead of all of `mck`?
Yes. Every module is intentionally decoupled. You can compile only `src/mm/pmm.c` and `src/sys/pic.c` into your existing kernel if that's all you need.

### Why C89 instead of C11/C23?
Strict C89 maximizes portability across legacy compilers, cross-compilers, and embedded/bare-metal toolchains while encouraging simple, predictable, zero-surprise code.

### Can I test my modules without booting QEMU?
Yes. Pure logic modules (`mm/pmm.c`, `mm/freelist.c`, `utils/*`, `buffer/ringbuffer.c`, `table/table.c`, `sys/sched.c`, `sys/ipc.c`, `shell/shell.c`, `drivers/keyboards/ps2.c`) compile cleanly with a standard host `gcc -std=c89` for unit testing.

---

## 2. Glossary

- **Freestanding**: A C environment with no operating system or standard library (`-ffreestanding -nostdlib`).
- **GDT (Global Descriptor Table)**: x86 table defining memory segments and privilege rings (Ring 0 / Ring 3).
- **IDT (Interrupt Descriptor Table)**: Table mapping CPU exception vectors and hardware IRQs to handler routines.
- **EOI (End of Interrupt)**: Signal sent to the 8259 PIC (`mck_pic_eoi`) indicating an IRQ handler has finished.
- **PIC (8259)**: Legacy Programmable Interrupt Controller that routes hardware IRQs to the CPU.
- **PIT (8253/8254)**: Programmable Interval Timer generating periodic clock interrupts (IRQ 0).
- **PMM (Physical Memory Manager)**: Allocates and frees physical 4KB RAM page frames.
- **VMM (Virtual Memory Manager)**: Manages page tables mapping virtual addresses to physical frames.
- **IPC (Inter-Process Communication)**: Mechanism allowing tasks to exchange messages safely.
- **Ring 0 / Ring 3**: Hardware privilege levels—Ring 0 is kernel mode; Ring 3 is restricted user mode.
