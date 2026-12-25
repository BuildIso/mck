# Writing Your First OS with `mck`

This tutorial walks you through initializing a minimal, functional OS kernel using `mck`—from bootloader entry to VGA/serial output, memory allocation, timer interrupts, keyboard input, cooperative scheduling, and a command shell.

---

## Step 1: Kernel Entry Point

Exclude `src/main.c` and create your own `kernel_main` entry point:

```c
#include "core.h"
#include "console/console.h"
#include "console/vga.h"
#include "drivers/serial/uart16550.h"
#include "drivers/keyboards/ps2.h"
#include "drivers/rtc.h"
#include "mm/pmm.h"
#include "mm/freelist.h"
#include "sys/gdt.h"
#include "sys/idt.h"
#include "sys/pic.h"
#include "sys/pit.h"
#include "sys/sched.h"
#include "sys/syscall.h"
#include "shell/shell.h"

static mck_uart16550 g_com1;
static mck_u32 g_pmm_bitmap[1024];
static mck_pmm g_pmm;
static unsigned char g_heap_pool[65536];
static mck_freelist g_heap;
static mck_gdt_entry g_gdt[5];
static mck_idt_entry g_idt[MCK_IDT_ENTRIES];
static mck_ps2_state g_kbd;

static void kernel_logger(const char *msg) {
    mck_console_write(msg);
    mck_console_write("\n");
    mck_uart16550_write(&g_com1, msg);
    mck_uart16550_write(&g_com1, "\n");
}
```

---

## Step 2: Early Console & Core Setup

```c
void kernel_early_init(void) {
    mck_console_vga_init((mck_u16 *)0xB8000, 80, 25);
    mck_console_vga_set_color(0x0A, 0x00);
    mck_uart16550_init(&g_com1, 0x3F8);
    core_set_logger(kernel_logger);
    core_init();
}
```

---

## Step 3: Memory & CPU Tables

```c
void kernel_mem_init(void) {
    mck_u32 i;
    mck_pmm_init(&g_pmm, g_pmm_bitmap, 32768);
    /* Replace this loop with your bootloader's usable RAM ranges */
    for (i = 256; i < 4096; ++i) {
        mck_pmm_mark_free(&g_pmm, i);
    }
    mck_freelist_init(&g_heap, g_heap_pool, sizeof(g_heap_pool));
    mck_gdt_init_flat(g_gdt, 5);
    mck_idt_init(g_idt, MCK_IDT_ENTRIES);
}
```

---

## Step 4: Shell Commands & Main Loop

```c
static int cmd_help(int argc, const char **argv) {
    (void)argc;
    (void)argv;
    core_log("Commands: help, version");
    return 0;
}

static int cmd_version(int argc, const char **argv) {
    (void)argc;
    (void)argv;
    core_log("mck OS 0.1");
    return 0;
}

void kernel_main(void) {
    kernel_early_init();
    kernel_mem_init();

    mck_pic_remap(0x20, 0x28);
    mck_pit_init(100);
    mck_ps2_init(&g_kbd);
    mck_sched_init();
    mck_syscall_init();

    mck_shell_init();
    mck_shell_register("help", "Show available commands", cmd_help);
    mck_shell_register("version", "Show OS version", cmd_version);

    mck_shell_exec("version", 0, 0);
    core_log("mck OS ready.");

    for (;;) {
        mck_sched_tick();
    }
}
```
