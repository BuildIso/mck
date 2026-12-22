# Troubleshooting Guide

Stuck on something? This guide covers the most common build, linker, boot, memory, interrupt, and driver issues when using `mck`.

---

## 1. Compiler & C89 Errors

### 1.1 `error: mixed declarations and code`
- **Symptom**: GCC fails with `ISO C90 forbids mixed declarations and code`.
- **Cause**: `mck` targets strict `-std=c89`. In C89, all local variables must be declared at the top of a block before any executable statements.
- **Fix**: Move all variable declarations to the beginning of the function or `{ ... }` block.

### 1.2 `fatal error: stdio.h: No such file or directory`
- **Symptom**: Freestanding cross-compiler (`x86_64-elf-gcc`) cannot find `<stdio.h>`.
- **Cause**: You included `src/main.c` in your freestanding kernel build. `src/main.c` is a hosted-only example.
- **Fix**: Remove `src/main.c` from your kernel build list and use your own kernel entry point (e.g., `kernel/init.c`).

---

## 2. Linker Errors

### 2.1 `undefined reference to inb` / `outb`
- **Symptom**: Linking fails on `uart16550.o`, `pic.o`, or `pit.o`.
- **Cause**: Port I/O functions `inb` and `outb` are architecture-specific assembly helpers.
- **Fix**: Assemble and link `asm/x64/util/io64.asm` (for 64-bit) or `asm/x86/util/io.asm` (for 32-bit).

### 2.2 `undefined reference to __stack_chk_fail`
- **Symptom**: Linker complains about missing `__stack_chk_fail`.
- **Cause**: Your compiler enables stack-smashing protection by default, which requires a libc runtime handler.
- **Fix**: Add `-fno-stack-protector` to your compiler flags, or implement `__stack_chk_fail(void)` in your kernel.

### 2.3 `multiple definition of ...`
- **Symptom**: Duplicate symbol errors during `ld`.
- **Cause**: Including `.c` files directly instead of `.h` headers, or linking both `ld/kernel.ld` and `ld/linker.ld`.
- **Fix**: Only `#include` header files from `include/` and pass a single linker script (`-T ld/kernel.ld`).

---

## 3. Boot & QEMU Triple Faults

### 3.1 QEMU Reboots Immediately (Triple Fault)
- **Symptom**: QEMU starts, flashes, and resets in a loop.
- **Cause**: Unhandled CPU exception (e.g., Page Fault or General Protection Fault) with no valid IDT, corrupted stack, or missing `-mno-red-zone` on `x86_64`.
- **Fix**:
  1. Ensure `-mno-red-zone` is passed to `x86_64-elf-gcc`.
  2. Run QEMU with `-d int,cpu_reset -no-reboot` to see the exact interrupt vector and faulting instruction pointer (`RIP`/`EIP`).
  3. Verify your stack pointer (`RSP`/`ESP`) is 16-byte aligned and points to mapped RAM.

---

## 4. Memory & PMM Issues

### 4.1 `mck_pmm_alloc_page` Always Returns `(mck_u32)-1`
- **Symptom**: Every call to `mck_pmm_alloc_page(&pmm)` fails.
- **Cause**: `mck_pmm_init` marks all physical pages as **used** by default for safety.
- **Fix**: Parse your bootloader's memory map and call `mck_pmm_mark_free(&pmm, page_index)` for every usable RAM page (excluding your kernel's own physical pages and the PMM bitmap itself).

### 4.2 `mck_heap_alloc` Returns `NULL` (`0`)
- **Symptom**: Allocation returns `0` even though `size` fits in the heap.
- **Cause**: The `align` parameter is not a power of two (e.g., `3` or `6`), or `size == 0`, or the heap buffer is `NULL`.
- **Fix**: Pass a power-of-two alignment (e.g., `4`, `8`, `16`, `4096`) and a non-zero `size`.

---

## 5. Interrupts (PIC & PIT) Issues

### 5.1 Timer Interrupts (IRQ 0) Never Fire
- **Symptom**: `mck_pit_init(100)` is called, but the timer IRQ handler never runs.
- **Fix**:
  1. Remap the 8259 PICs so IRQs don't collide with CPU exceptions: `mck_pic_remap(0x20, 0x28);`
  2. Unmask IRQ 0: `mck_pic_unmask(0);`
  3. Initialize the PIT: `mck_pit_init(100);`
  4. Enable CPU interrupts (`sti`).

### 5.2 Timer Fires Once and Then Stops
- **Symptom**: IRQ 0 fires exactamente one time, then no more interrupts arrive.
- **Cause**: End-of-Interrupt (EOI) was not sent to the PIC.
- **Fix**: Call `mck_pic_eoi(0);` at the end of your IRQ 0 handler before `iret` / `iretq`.

---

## 6. Console & Serial (VGA / UART16550) Issues

### 6.1 VGA Console Prints Nothing
- **Symptom**: `mck_console_write("...")` produces no output on screen.
- **Cause**: `mck_console_vga_init` was not called, or `0` was passed for `buffer`, `cols`, or `rows`.
- **Fix**: Call `mck_console_vga_init((mck_u16 *)0xB8000, 80, 25);` before writing.

### 6.2 Serial Output Is Garbled or Missing in QEMU
- **Symptom**: `mck_uart16550_write` produces nothing or garbage.
- **Fix**: Initialize COM1 (`0x3F8`) with `mck_uart16550_init(&com1, 0x3F8);` and launch QEMU with `-serial stdio`.
