# mck — Minimal Core Kit (Full Documentation)

`mck` (**Minimal Core Kit**) is a modular, freestanding C89 foundation kit designed to help operating system developers avoid rewriting low-level boilerplate from scratch. It provides clean, zero-dependency building blocks for memory management, CPU tables, interrupts, scheduling, IPC, hardware drivers, console/serial output, boot parsing, utilities, and kernel shell dispatch.

---

## 1. Philosophy & Design Goals

- **Freestanding C89 First**: Every kernel module compiles cleanly with `-std=c89 -ffreestanding -nostdlib`. No hidden `malloc`, `printf`, or libc dependencies exist in kernel modules.
- **Explicit Memory Ownership**: Subsystems operate on caller-provided buffers or fixed-size static tables. No silent dynamic allocation occurs behind the developer's back.
- **Safety by Default**: All public APIs guard against null pointers, zero-capacity division, alignment errors, and integer overflow wraparound.
- **Modular Adoption**: Use only the modules you need—drop in `mm/pmm.c` and `sys/pic.c` into an existing kernel, or adopt the full foundation stack.
- **Dual-Mode Friendly**: Test pure logic in hosted mode (`gcc -std=c89`) and deploy the exact same code into your `x86` or `x86_64` kernel.

---

## 2. Complete Module Overview

| Subsystem | Headers | Sources | Purpose |
| --- | --- | --- | --- |
| Core | `include/core.h` | `src/core/core.c` | Fixed-size types, result codes, logger callback |
| Drivers & Modules | `include/drivers.h`, `include/modules.h` | `src/drivers/drivers.c`, `src/modules/modules.c` | Static driver and module lifecycle registries |
| Physical Memory (PMM) | `include/mm/pmm.h` | `src/mm/pmm.c` | Bitmap-based 4KB physical page frame allocator |
| Virtual Memory (VMM) | `include/mm/vmm.h` | `src/mm/vmm.c` | Portable 2-level page table manager |
| Heap & Allocators | `include/mm/mm.h`, `include/mm/heap.h`, `include/mm/freelist.h` | `src/mm/mm.c`, `src/mm/heap.c`, `src/mm/freelist.c` | Bump, aligned heap, and coalescing free-list (`alloc`/`free`) |
| CPU Tables | `include/sys/gdt.h`, `include/sys/idt.h` | `src/sys/gdt.c`, `src/sys/idt.c` | Flat GDT descriptor builder and IDT/ISR dispatcher |
| Interrupts & Timer | `include/sys/pic.h`, `include/sys/pit.h` | `src/sys/pic.c`, `src/sys/pit.c` | 8259 PIC remap/mask/EOI and 8253/8254 PIT timer |
| Scheduling & Sync | `include/sys/sched.h`, `include/sys/spinlock.h`, `include/sys/ipc.h` | `src/sys/sched.c`, `src/sys/spinlock.c`, `src/sys/ipc.c` | Cooperative round-robin scheduler, spinlock, IPC queue |
| Syscalls | `include/sys/syscall.h` | `src/sys/syscall.c` | Fixed-size system call dispatch table |
| Boot | `include/boot/multiboot2.h` | `src/boot/multiboot2.c` | Multiboot2 magic check and tag parser |
| Console & Serial | `include/console/vga.h`, `include/drivers/serial/uart16550.h` | `src/console/vga.c`, `src/drivers/serial/uart16550.c` | VGA text mode (`\n`, `\r`, `\b`, `\t`, scroll) and UART16550 |
| Hardware Drivers | `include/drivers/keyboards/ps2.h`, `include/drivers/rtc.h`, `include/drivers/pci.h` | `src/drivers/keyboards/ps2.c`, `src/drivers/rtc.c`, `src/drivers/pci.c` | PS/2 Set 1 decoder, CMOS RTC clock, PCI config reader |
| Kernel Shell | `include/shell/shell.h` | `src/shell/shell.c` | Minimal command registry and dispatcher |
| Data Structures & Utils | `include/utils/*`, `include/buffer/ringbuffer.h`, `include/bit/bitset.h`, `include/table/table.h`, `include/event/event.h` | `src/utils/*`, `src/buffer/ringbuffer.c`, `src/bit/bitset.c`, `src/table/table.c`, `src/event/event.c` | Safe memory, string, list, ringbuffer, bitset, hash table, event queue |
| Checksums | `include/crypto/crc32.h` | `src/crypto/crc32.c` | Standard IEEE 802.3 CRC32 |

---

## 3. Documentation Index

Every guide in `mck/docs/` has an exact HTML mirror in `mck.html/docs/`:

- [Complete API Reference](API_REFERENCE.md) — Exhaustive reference of all 57 public headers in `include/`
- [Usage Guide](USAGE_GUIDE.md) — Practical API usage for every `mck` module (sections 1–60)
- [How to Build & Run](HOW_TO_BUILD.md) — Hosted, freestanding `x86`/`x86_64`, NASM, linker scripts, ISO, QEMU + GDB
- [Troubleshooting Guide](TROUBLESHOOTING.md) — Solutions for compiler, linker, boot, memory, interrupt, and driver issues
- [Architecture & Memory Map](ARCHITECTURE.md) — Layered design, boot sequence, physical/virtual memory layout
- [Interrupts & Exceptions Guide](INTERRUPTS.md) — GDT, IDT, ISR dispatch, 8259 PIC, and 8253/8254 PIT
- [Writing Your First OS with mck](FIRST_OS_TUTORIAL.md) — Step-by-step tutorial from boot entry to interactive shell
- [FAQ & Glossary](FAQ.md) — Frequently asked questions and OS development terminology
- [Security Policy](../SECURITY.md) — Vulnerability reporting, threat model, memory safety, and hardening flags
