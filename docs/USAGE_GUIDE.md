# mck Usage Guide

This document explains how to use every major component of mck, including the C core, utilities, C++ wrappers, assembly files, and the kernel structure.  
It is intended as a practical reference for developers integrating mck into their own OS projects.

---

# 1. Core (C89)

## Files
- include/core.h  
- src/core/*  

## Purpose
The core provides:
- fixed-size integer types  
- result codes  
- logging callback  
- initialization state  

## Usage
```c
core_init();
core_set_logger(my_logger);
core_log("message");
```

---

# 2. Drivers

## Files
- include/drivers.h  
- src/drivers/*  

## Purpose
Static driver registry.

## Usage
```c
mck_driver drv = { "driver", driver_init };
drivers_register(&drv);
drivers_init_all();
```

---

# 3. Modules

## Files
- include/modules.h  
- src/modules/*  

## Purpose
Static module registry.

## Usage
```c
mck_module mod = { "module", module_init };
modules_register(&mod);
modules_init_all();
```

---

# 4. Utilities

# 4.1 Memory Utilities

## Files
- include/utils/mem.h  
- src/utils/mem.c  

## Usage
```c
mck_arena arena;
mck_arena_init(&arena, buffer, size);
void* p = mck_arena_alloc(&arena, 128);
```

---

# 4.2 Static List

## Files
- include/utils/list.h  
- src/utils/list.c  

## Usage
```c
void* storage[16];
mck_list list;
mck_list_init(&list, storage, 16);
mck_list_push(&list, item);
```

---

# 4.3 String Utilities

## Files
- include/utils/string.h  
- src/utils/string.c  

## Usage
```c
mck_str_len("abc");
mck_str_cmp("a", "b");
```

---

# 5. Math

## Files
- include/math/math.h  
- src/math/math.c  

## Usage
```c
mck_min_u32(a, b);
mck_clamp_u32(v, min, max);
```

---

# 6. Logging

## Files
- include/log/log.h  
- src/log/log.c  

## Usage
```c
mck_log_set_callback(my_logger);
mck_log_msg(MCK_LOG_INFO, "message");
```

---

# 7. Config

## Files
- include/config/config.h  
- src/config/config.c  

## Usage
```c
mck_config cfg = { "project", 1, 0, 0 };
mck_config_set(&cfg);
```

---

# 8. Debug

# 8.1 Assert

## Files
- include/debug/assert.h  
- src/debug/assert.c  

## Usage
```c
mck_assert(x != 0, "x must not be zero");
```

---

# 8.2 Panic (kernel)

## Files
- kernel/debug/panic.c  
- include/debug/panic.h  

## Usage
```c
kernel_panic("fatal error");
```

---

# 9. Buffer Utilities

# 9.1 Ring Buffer

## Files
- include/buffer/ringbuffer.h  
- src/buffer/ringbuffer.c  

## Usage
```c
mck_ringbuffer rb;
mck_ringbuffer_init(&rb, buffer, capacity);
mck_ringbuffer_push(&rb, value);
mck_ringbuffer_pop(&rb, &out);
```

---

# 10. Bitset

## Files
- include/bit/bitset.h  
- src/bit/bitset.c  

## Usage
```c
mck_bitset bs;
mck_bitset_init(&bs, storage, 128);
mck_bitset_set(&bs, 5);
```

---

# 11. Hash Table

## Files
- include/table/table.h  
- src/table/table.c  

## Usage
```c
mck_table t;
mck_table_init(&t, entries, capacity);
mck_table_set(&t, "key", value);
void* v = mck_table_get(&t, "key");
```

---

# 12. Event Queue

## Files
- include/event/event.h  
- src/event/event.c  

## Usage
```c
mck_event_queue q;
mck_event_queue_init(&q, buffer, capacity);
mck_event_push(&q, handler, userdata);
mck_event_dispatch(&q);
```

---

# 13. Time System

## Files
- include/time/time.h  
- src/time/time.c  

## Usage
```c
mck_time_init(1);   // 1 tick = 1 ms
mck_time_tick();    // called by timer interrupt
mck_time_ms();
mck_time_seconds();
```

---

# 14. Assembly (x86)

## Directories
- asm/x86/boot/  
- asm/x86/cpu/  
- asm/x86/mem/  
- asm/x86/util/  

## Purpose
- boot sector  
- GDT  
- IDT  
- ISR stubs  
- paging  
- port I/O  
- CPU utilities  

These files must be integrated into a real boot pipeline.

---

# 15. Assembly (x86_64)

## Directories
- asm/x64/boot/  
- asm/x64/cpu/  
- asm/x64/mem/  
- asm/x64/util/  

## Purpose
- 64-bit kernel entry  
- GDT/IDT  
- paging helpers  
- port I/O  
- CPU utilities  

Requires a bootloader that already enabled long mode.

---

# 16. C++ Layer

# 16.1 C++ Core

## Files
- cpp/core/core.hpp  
- cpp/utils/vector.hpp  
- cpp/utils/string.hpp  

## Purpose
Minimal C++ core helpers (no exceptions, no RTTI, no STL).

---

# 17. Kernel

## Directories
- kernel/  
- kernel/arch/x86_64/  
- kernel/mm/  
- kernel/sched/  
- kernel/debug/  

## Key Files
- kernel/init.c  
- kernel/kernel.h  
- kernel/debug/panic.c  
- kernel/arch/x86_64/startup.asm  
- kernel/arch/x86_64/entry.c  

## Usage
```c
void kmain(void) {
    kernel_init();
    kernel_run();
}
```

---

# 18. Linker Script

## Files
- ld/kernel.ld

## Purpose
Defines memory layout, kernel entry, sections, and alignment rules.

---

# 19. Build System

mck does not impose a build system.  
You may use Make, CMake, custom scripts, or any other method.

# 19.1 Tools

## Files
- tools/*

## Purpose
Build scripts, helper utilities, and automation.

---

# 20. Extending mck

You can add:
- drivers  
- modules  
- architecture-specific code  
- memory management  
- filesystem  
- scheduler  
- multitasking  
- device drivers  

mck is designed to be extended freely.

---

# 21. Rust Integration

## Files
- rust/Cargo.toml
- rust/.cargo/config.toml
- rust/src/lib.rs

## Purpose
Provides optional Rust modules compiled as a static library (`libmck_rust.a`) usable from C.

## Usage (C side)
extern unsigned int mck_rust_add(unsigned int a, unsigned int b);

unsigned int v = mck_rust_add(2, 3);

# 22. Installer

---

## Files
- installer/*

## Purpose
Packaging, distribution, or installation helpers for mck.

# 23. Documentation System

---

## Files
- docs/*

## Purpose
Static documentation pages for mck (HTML, CSS, wiki-style layout).

---

# 24. Build Directory

## Files
- build/*

## Purpose
Intermediate build artifacts, object files, and generated binaries.

---

# 25. Root Source Directory

## Files
- src/*

## Purpose
Shared C sources not tied to kernel or utilities.

---

# 26. Repository Rules

## Files
- .gitattributes

## Purpose
Forces LF line endings across all platforms for OSDev compatibility.

---

# 27. Git Ignore Rules

## Files
- .gitignore

## Purpose
Excludes build artifacts, Rust target/, temporary files, and editor caches.

---

## 28. Device System

### Files
- `include/device/device.h`  
- `src/device/device.c`

### Purpose  
Minimal device registry for storing and retrieving devices by name.

### Usage
```c
mck_device devices[16];
mck_device_registry reg;

mck_device_registry_init(&reg, devices, 16);
mck_device_register(&reg, "uart0", uart_ptr);

mck_device *dev = mck_device_find(&reg, "uart0");
```

---

## 29. TTY Layer

### Files
- `include/tty/tty.h`  
- `src/tty/tty.c`

### Purpose  
Simple TTY abstraction on top of console or serial output.

### Usage
```c
mck_tty_set_write(my_write);
mck_tty_set_putc(my_putc);

mck_tty_write("Hello");
mck_tty_putc('A');
```

---

## 30. VFS Layer

### Files
- `include/vfs/vfs.h`  
- `src/vfs/vfs.c`

### Purpose  
Minimal virtual filesystem interface.  
Provides root node and lookup callback.

### Usage
```c
mck_vfs_node root = { "root", 0, 0 };
mck_vfs_set_root(&root);
mck_vfs_set_lookup(my_lookup);

mck_vfs_node *n = mck_vfs_lookup("/path");
```

---

## 31. Crypto (CRC32)

### Files
- `include/crypto/crc32.h`  
- `src/crypto/crc32.c`

### Purpose  
Minimal CRC32 implementation (polynomial 0xEDB88320).

### Usage
```c
unsigned long crc = mck_crc32(data, size);
```

---

## 32. Extra Math (Random)

### Files
- `include/math/extra/random.h`  
- `src/math/extra/random.c`

### Purpose  
Simple linear congruential generator (LCG).

### Usage
```c
mck_rand_seed(1234);
unsigned long v = mck_rand_next();
```

---

## 33. Dynamic Buffer

### Files
- `include/utils/buffer.h`  
- `src/utils/buffer.c`

### Purpose  
Minimal growable byte buffer.

### Usage
```c
unsigned char storage[64];
mck_buffer buf;

mck_buffer_init(&buf, storage, 64);
mck_buffer_push(&buf, 0x42);
```

---

## 34. Format Utilities

### Files
- `include/utils/format.h`  
- `src/utils/format.c`

### Purpose  
Minimal integer formatting (decimal and hex).

### Usage
```c
char tmp[32];
mck_format_u32(tmp, 12345);
mck_format_hex_u32(tmp, 0xABCD);
```

---

## 35. Architecture Common Helpers

### Files
- `kernel/arch/common/cpu.h`  
- `kernel/arch/common/cpu.c`

### Purpose  
Architecture‑independent CPU helpers.

### Usage
```c
mck_cpu_pause();
mck_cpu_halt();
```

---

# 36. Heap Allocator (Standalone)

## Files
- `include/mm/heap.h`  
- `src/mm/heap.c`

## Purpose  
Minimal bump‑pointer heap allocator with alignment support.

## Usage
```c
mck_heap h;
mck_heap_init(&h, buffer, size);
void* p = mck_heap_alloc(&h, 128, 8);
mck_heap_reset(&h);
```

---

# 37. VGA Console Backend

## Files
- `include/console/vga.h`  
- `src/console/vga.c`

## Purpose  
Text‑mode VGA backend (80×25 or custom), pluggable into the console layer.

## Usage
```c
mck_console_vga_init((mck_u16*)0xB8000, 80, 25);
mck_console_vga_set_color(15, 1);
mck_console_write("Hello VGA");
```

---

# 38. UART 16550 Serial Driver

## Files
- `include/drivers/serial/uart16550.h`  
- `src/drivers/serial/uart16550.c`

## Purpose  
Minimal UART 16550 driver for serial output (COM1/COM2).

## Usage
```c
mck_uart16550 u;
mck_uart16550_init(&u, 0x3F8);
mck_uart16550_write(&u, "Hello serial\n");
```

---

# 39. RAMFS (Static In‑Memory Filesystem)

## Files
- `include/storage/ramfs.h`  
- `src/storage/ramfs.c`

## Purpose  
Simple static read‑only RAM filesystem.

## Usage
```c
ramfs_file files[] = {
    { "hello.txt", data, size }
};

ramfs_init(files, 1);
const ramfs_file* f = ramfs_get("hello.txt");
```

---

# 40. VRAMFS (Video RAM Filesystem)

## Files
- `include/storage/vramfs/m_vramfs.h`  
- `include/storage/vramfs/q_vramfs.h`  
- `src/storage/vramfs/m_vramfs.c`  
- `src/storage/vramfs/q_vramfs.c`

## Purpose  
Writable filesystem stored directly in **video memory (VRAM)**.  
Supports creation, deletion, writing, truncation, lookup, and quantity metrics.

## Usage
```c
vramfs fs;
vramfs_file table[16];
unsigned char* vram = (unsigned char*)0xA0000;

vramfs_init(&fs, vram, 65536, table, 16);
vramfs_create(&fs, "sprite.raw", sprite_data, sprite_size);

const vramfs_file* f = vramfs_find(&fs, "sprite.raw");
unsigned long free = vramfs_free(&fs);
```

---

# 41. Audio (PC Speaker Beep)

## Files
- `include/audio/beep.h`  
- `src/audio/beep.c`

## Purpose  
Minimal PC speaker control (frequency beep).

## Usage
```c
beep_play(440);
beep_stop();
```

---

# 42. Graphics System (Framebuffer)

## Files
- `include/graphics/graphics.h`  
- `src/graphics/graphics.c`

## Purpose  
Basic framebuffer drawing: pixel write and screen clear.

## Usage
```c
gfx_surface s = { fb, width, height, pitch };
gfx_set_surface(&s);
gfx_putpixel(10, 10, 0xFF0000);
gfx_clear(0x000000);
```

---

# 43. GUI Layer (Rectangles & Blitting)

## Files
- `include/gui/gui.h`  
- `src/gui/gui.c`

## Purpose  
Minimal GUI primitives: rectangle fill and bitmap blit.

## Usage
```c
gui_surface s = { fb, width, height, pitch };
gui_set_surface(&s);

gui_fill_rect(0, 0, 100, 50, 0x00FF00);
gui_blit(10, 10, image_data, w, h);
```

---

# 44. Networking System

## Files
- `include/net/net.h`  
- `src/net/net.c`

## Purpose  
Packet queue + RX handler + polling loop.

## Usage
```c
net_init();
net_set_rx_handler(my_handler);
net_receive(data, size);
net_poll();
```

---

# 45. Input System

## Files
- `include/input/input.h`  
- `src/input/input.c`

## Purpose  
Generic input event queue with user-defined handler.

## Usage
```c
input_init();
input_set_handler(my_handler);
input_push(code, value);
input_poll();
```


---

# 46. Physical Memory Manager (PMM)

## Files
- `include/mm/pmm.h`  
- `src/mm/pmm.c`

## Purpose  
Bitmap-based 4KB physical page frame allocator.

## Usage
```c
mck_u32 bitmap[1024];
mck_pmm pmm;
mck_pmm_init(&pmm, bitmap, 32768);
mck_pmm_mark_free(&pmm, 0);
mck_u32 page = mck_pmm_alloc_page(&pmm);
mck_pmm_free_page(&pmm, page);
```

---

# 47. 8259 PIC (Interrupt Controller)

## Files
- `include/sys/pic.h`  
- `src/sys/pic.c`

## Purpose  
Remaps, masks, unmasks, and sends End-of-Interrupt (EOI) to the 8259 PICs.

## Usage
```c
mck_pic_remap(0x20, 0x28);
mck_pic_unmask(0);
mck_pic_eoi(0);
```

---

# 48. 8253/8254 PIT Timer

## Files
- `include/sys/pit.h`  
- `src/sys/pit.c`

## Purpose  
Configures PIT channel 0 to fire periodic timer interrupts at a given frequency.

## Usage
```c
mck_pit_init(100);
```


---

# 49. PS/2 Keyboard Scancode Decoder

## Files
- `include/drivers/keyboards/ps2.h`  
- `src/drivers/keyboards/ps2.c`

## Purpose  
Decodes PS/2 Set 1 keyboard scancodes into ASCII characters with Shift and CapsLock state tracking.

## Usage
```c
mck_ps2_state kbd;
mck_ps2_init(&kbd);
char c = mck_ps2_decode(&kbd, scancode);
```

---

# 50. Cooperative Task Scheduler

## Files
- `include/sys/sched.h`  
- `src/sys/sched.c`

## Purpose  
Fixed-size round-robin cooperative task scheduler with block and unblock support.

## Usage
```c
mck_sched_init();
mck_u32 tid = mck_sched_add(my_task, 0);
mck_sched_tick();
```

---

# 51. Syscall Dispatcher

## Files
- `include/sys/syscall.h`  
- `src/sys/syscall.c`

## Purpose  
Static system call dispatch table for kernel/userland boundaries.

## Usage
```c
mck_syscall_init();
mck_syscall_register(1, sys_write);
long ret = mck_syscall_dispatch(1, fd, buf, len, 0);
```


---

# 52. Free-List Allocator (malloc/free)

## Files
- `include/mm/freelist.h`  
- `src/mm/freelist.c`

## Purpose  
Coalescing free-list heap allocator supporting dynamic allocation and freeing over a caller-provided memory buffer. Aligns blocks to 8 bytes and prevents integer overflow wraparound.

## Usage
```c
static unsigned char pool[65536];
mck_freelist fl;
mck_freelist_init(&fl, pool, sizeof(pool));
void *p = mck_freelist_alloc(&fl, 256);
mck_freelist_free(&fl, p);
unsigned long free_left = mck_freelist_free_bytes(&fl);
```

---

# 53. Virtual Memory Manager (VMM)

## Files
- `include/mm/vmm.h`  
- `src/mm/vmm.c`

## Purpose  
Portable 2-level page table manager (1024 entries per level) supporting mapping, unmapping, and virtual-to-physical translation using caller-provided frame allocation callbacks.

## Usage
```c
mck_vmm vmm;
mck_vmm_init(&vmm, page_dir, alloc_frame_cb, free_frame_cb, &pmm);
mck_vmm_map(&vmm, 0x00100000UL, 0x00100000UL, MCK_VMM_PRESENT | MCK_VMM_WRITABLE);
unsigned long phys;
if (mck_vmm_translate(&vmm, 0x00100000UL, &phys)) {
    /* phys contains the mapped physical address */
}
mck_vmm_unmap(&vmm, 0x00100000UL);
```

---

# 54. Spinlock

## Files
- `include/sys/spinlock.h`  
- `src/sys/spinlock.c`

## Purpose  
Lightweight synchronization primitive for protecting shared kernel structures from concurrent access.

## Usage
```c
mck_spinlock lock;
mck_spinlock_init(&lock);
mck_spinlock_lock(&lock);
/* critical section */
mck_spinlock_unlock(&lock);
```

---

# 55. Interrupt Descriptor Table (IDT)

## Files
- `include/sys/idt.h`  
- `src/sys/idt.c`

## Purpose  
Encodes interrupt gate descriptors and dispatches CPU exceptions and hardware IRQs (vectors 0–255) to registered C handlers.

## Usage
```c
static mck_idt_entry idt[MCK_IDT_ENTRIES];
mck_idt_init(idt, MCK_IDT_ENTRIES);
mck_idt_set_gate(idt, MCK_IDT_ENTRIES, 32, (unsigned long)irq0_stub, 0x08, 0x8E);
mck_idt_register_handler(32, timer_handler);
mck_idt_dispatch(32, 0);
```

---

# 56. Global Descriptor Table (GDT)

## Files
- `include/sys/gdt.h`  
- `src/sys/gdt.c`

## Purpose  
Builds x86 GDT entries and initializes a standard 5-entry flat memory model (null, kernel code, kernel data, user code, user data).

## Usage
```c
static mck_gdt_entry gdt[5];
mck_gdt_init_flat(gdt, 5);
```

---

# 57. Multiboot2 Tag Parser

## Files
- `include/boot/multiboot2.h`  
- `src/boot/multiboot2.c`

## Purpose  
Validates the Multiboot2 magic value (`0x36D76289`) and safely iterates or searches tags (memory map, command line, framebuffer).

## Usage
```c
if (mck_mb2_check_magic(magic)) {
    const mck_mb2_tag *mmap = mck_mb2_find_tag(mbi_addr, MCK_MB2_TAG_MMAP);
    mck_mb2_parse(mbi_addr, my_tag_callback, 0);
}
```

---

# 58. CMOS Real-Time Clock (RTC)

## Files
- `include/drivers/rtc.h`  
- `src/drivers/rtc.c`

## Purpose  
Reads the current date and time from the x86 CMOS RTC, automatically converting BCD values to binary when needed.

## Usage
```c
mck_rtc_time now;
mck_rtc_read(&now);
```

---

# 59. PCI Configuration Space Reader

## Files
- `include/drivers/pci.h`  
- `src/drivers/pci.c`

## Purpose  
Reads 32-bit PCI configuration registers, vendor IDs, and device IDs using I/O ports `0xCF8`/`0xCFC`.

## Usage
```c
mck_u16 vendor = mck_pci_vendor_id(0, 0, 0);
if (vendor != 0xFFFF) {
    mck_u16 device = mck_pci_device_id(0, 0, 0);
}
```

---

# 60. Inter-Process Communication (IPC) & Kernel Shell

## Files
- `include/sys/ipc.h`, `src/sys/ipc.c`  
- `include/shell/shell.h`, `src/shell/shell.c`

## Purpose  
Provides a fixed-size message queue for task-to-task IPC and a lightweight command registry/dispatcher for building an interactive kernel shell.

## Usage
```c
static mck_ipc_msg msgs[16];
mck_ipc_queue q;
mck_ipc_msg m = { 1, 2, 10, 42 };
mck_ipc_init(&q, msgs, 16);
mck_ipc_send(&q, &m);
mck_ipc_recv(&q, &m);

mck_shell_init();
mck_shell_register("help", "List available commands", cmd_help);
mck_shell_exec("help", 0, 0);
```
