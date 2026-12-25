# `mck` Complete API Reference

This exhaustive reference documents **every single public header** in `mck` (**Minimal Core Kit**).
Each entry lists the exact header path, corresponding source implementation (when present), dependencies, macros, complete C89 declaration block, and integration notes.

- **Total Headers Documented**: 57
- **Subsystems Covered**: 11
- **Language Standard**: Freestanding C89 (`-std=c89 -ffreestanding -nostdlib`)

---

## Table of Contents

### Hardware Drivers
- [`include/audio/beep.h`](#audio-beep-h)
- [`include/device/device.h`](#device-device-h)
- [`include/drivers/keyboards/AZERTY.h`](#drivers-keyboards-azerty-h)
- [`include/drivers/keyboards/ps2.h`](#drivers-keyboards-ps2-h)
- [`include/drivers/keyboards/QWERTY.h`](#drivers-keyboards-qwerty-h)
- [`include/drivers/pci.h`](#drivers-pci-h)
- [`include/drivers/rtc.h`](#drivers-rtc-h)
- [`include/drivers/serial/uart16550.h`](#drivers-serial-uart16550-h)
- [`include/input/input.h`](#input-input-h)
- [`include/io/io.h`](#io-io-h)

### Utilities & Data Structures
- [`include/bit/bitset.h`](#bit-bitset-h)
- [`include/buffer/ringbuffer.h`](#buffer-ringbuffer-h)
- [`include/crypto/crc32.h`](#crypto-crc32-h)
- [`include/event/event.h`](#event-event-h)
- [`include/math/extra/random.h`](#math-extra-random-h)
- [`include/math/math.h`](#math-math-h)
- [`include/table/table.h`](#table-table-h)
- [`include/utils/buffer.h`](#utils-buffer-h)
- [`include/utils/format.h`](#utils-format-h)
- [`include/utils/list.h`](#utils-list-h)
- [`include/utils/mem.h`](#utils-mem-h)
- [`include/utils/string.h`](#utils-string-h)

### Boot & Firmware
- [`include/boot/multiboot2.h`](#boot-multiboot2-h)

### Diagnostics & Config
- [`include/config/config.h`](#config-config-h)
- [`include/debug/assert.h`](#debug-assert-h)
- [`include/debug/panic.h`](#debug-panic-h)
- [`include/log/log.h`](#log-log-h)

### Console & Display
- [`include/console/console.h`](#console-console-h)
- [`include/console/vga.h`](#console-vga-h)
- [`include/graphics/graphics.h`](#graphics-graphics-h)
- [`include/gui/gui.h`](#gui-gui-h)
- [`include/tty/tty.h`](#tty-tty-h)

### Core Foundation
- [`include/core.h`](#core-h)
- [`include/drivers.h`](#drivers-h)
- [`include/modules.h`](#modules-h)

### Storage & Filesystems
- [`include/fs/fs.h`](#fs-fs-h)
- [`include/storage/ramfs.h`](#storage-ramfs-h)
- [`include/storage/vramfs/m_vramfs.h`](#storage-vramfs-m-vramfs-h)
- [`include/storage/vramfs/q_vramfs.h`](#storage-vramfs-q-vramfs-h)
- [`include/vfs/vfs.h`](#vfs-vfs-h)

### Memory Management
- [`include/mm/freelist.h`](#mm-freelist-h)
- [`include/mm/heap.h`](#mm-heap-h)
- [`include/mm/mm.h`](#mm-mm-h)
- [`include/mm/pmm.h`](#mm-pmm-h)
- [`include/mm/vmm.h`](#mm-vmm-h)

### Networking & Time
- [`include/net/net.h`](#net-net-h)
- [`include/time/time.h`](#time-time-h)

### Shell & Interaction
- [`include/shell/shell.h`](#shell-shell-h)

### CPU, Interrupts & Kernel Services
- [`include/sys/gdt.h`](#sys-gdt-h)
- [`include/sys/idt.h`](#sys-idt-h)
- [`include/sys/ipc.h`](#sys-ipc-h)
- [`include/sys/pic.h`](#sys-pic-h)
- [`include/sys/pit.h`](#sys-pit-h)
- [`include/sys/sched.h`](#sys-sched-h)
- [`include/sys/spinlock.h`](#sys-spinlock-h)
- [`include/sys/sys.h`](#sys-sys-h)
- [`include/sys/syscall.h`](#sys-syscall-h)

---

## Hardware Drivers

### 1. `include/audio/beep.h`

- **Header**: `include/audio/beep.h`
- **Implementation**: `src/audio/beep.c`
- **Subsystem**: Hardware Drivers
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef AUDIO_BEEP_H
#define AUDIO_BEEP_H

void beep_play(unsigned long freq);
void beep_stop(void);

#endif
```

#### Integration & Safety Notes

Compile `src/audio/beep.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 2. `include/device/device.h`

- **Header**: `include/device/device.h`
- **Implementation**: `src/device/device.c`
- **Subsystem**: Hardware Drivers
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef MCK_DEVICE_H
#define MCK_DEVICE_H

/* Minimal device registry for mck */

typedef struct mck_device {
    const char *name;
    void *userdata;
} mck_device;

typedef struct {
    mck_device *devices;
    unsigned long capacity;
    unsigned long count;
} mck_device_registry;

void mck_device_registry_init(mck_device_registry *reg,
                              mck_device *storage,
                              unsigned long capacity);

int mck_device_register(mck_device_registry *reg,
                        const char *name,
                        void *userdata);

mck_device *mck_device_find(mck_device_registry *reg,
                            const char *name);

#endif
```

#### Integration & Safety Notes

Compile `src/device/device.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 3. `include/drivers/keyboards/AZERTY.h`

- **Header**: `include/drivers/keyboards/AZERTY.h`
- **Implementation**: `src/drivers/keyboards/AZERTY.c`
- **Subsystem**: Hardware Drivers
- **Includes**: `<core.h>`

#### Public Declarations

```c
#ifndef MCK_KEYBOARD_AZERTY_H
#define MCK_KEYBOARD_AZERTY_H

#include <core.h>

/* AZERTY keyboard layout mapping for scancodes 0–127 */

extern const char mck_kb_azerty_normal[128];
extern const char mck_kb_azerty_shift[128];

/* Returns ASCII char from scancode + shift state */
char mck_kb_azerty_translate(unsigned char scancode, int shift);

#endif /* MCK_KEYBOARD_AZERTY_H */
```

#### Integration & Safety Notes

Compile `src/drivers/keyboards/AZERTY.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 4. `include/drivers/keyboards/ps2.h`

- **Header**: `include/drivers/keyboards/ps2.h`
- **Implementation**: `src/drivers/keyboards/ps2.c`
- **Subsystem**: Hardware Drivers
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_DRIVERS_KEYBOARDS_PS2_H
#define MCK_DRIVERS_KEYBOARDS_PS2_H

#include "core.h"

typedef struct mck_ps2_state {
    int shift;
    int caps_lock;
} mck_ps2_state;

/* Resets the PS/2 keyboard modifier state. */
void mck_ps2_init(mck_ps2_state *state);

/* Decodes a PS/2 Set 1 scancode into an ASCII character, or 0 if non-printable/release. */
char mck_ps2_decode(mck_ps2_state *state, mck_u8 scancode);

#endif
```

#### Integration & Safety Notes

Compile `src/drivers/keyboards/ps2.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 5. `include/drivers/keyboards/QWERTY.h`

- **Header**: `include/drivers/keyboards/QWERTY.h`
- **Implementation**: `src/drivers/keyboards/QWERTY.c`
- **Subsystem**: Hardware Drivers
- **Includes**: `<core.h>`

#### Public Declarations

```c
#ifndef MCK_KEYBOARD_QWERTY_H
#define MCK_KEYBOARD_QWERTY_H

#include <core.h>

/* QWERTY keyboard layout mapping for scancodes 0–127 */

extern const char mck_kb_qwerty_normal[128];
extern const char mck_kb_qwerty_shift[128];

char mck_kb_qwerty_translate(unsigned char scancode, int shift);

#endif /* MCK_KEYBOARD_QWERTY_H */
```

#### Integration & Safety Notes

Compile `src/drivers/keyboards/QWERTY.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 6. `include/drivers/pci.h`

- **Header**: `include/drivers/pci.h`
- **Implementation**: `src/drivers/pci.c`
- **Subsystem**: Hardware Drivers
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_DRIVERS_PCI_H
#define MCK_DRIVERS_PCI_H

#include "core.h"

/* Reads a 32-bit value from PCI configuration space. */
mck_u32 mck_pci_read32(mck_u8 bus, mck_u8 slot, mck_u8 func, mck_u8 offset);

/* Reads the 16-bit vendor ID for the specified PCI device (0xFFFF if absent). */
mck_u16 mck_pci_vendor_id(mck_u8 bus, mck_u8 slot, mck_u8 func);

/* Reads the 16-bit device ID for the specified PCI device. */
mck_u16 mck_pci_device_id(mck_u8 bus, mck_u8 slot, mck_u8 func);

#endif
```

#### Integration & Safety Notes

Compile `src/drivers/pci.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 7. `include/drivers/rtc.h`

- **Header**: `include/drivers/rtc.h`
- **Implementation**: `src/drivers/rtc.c`
- **Subsystem**: Hardware Drivers
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_DRIVERS_RTC_H
#define MCK_DRIVERS_RTC_H

#include "core.h"

typedef struct mck_rtc_time {
    mck_u8 second;
    mck_u8 minute;
    mck_u8 hour;
    mck_u8 day;
    mck_u8 month;
    mck_u16 year;
} mck_rtc_time;

/* Reads the current date and time from the x86 CMOS Real-Time Clock. */
void mck_rtc_read(mck_rtc_time *out);

#endif
```

#### Integration & Safety Notes

Compile `src/drivers/rtc.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 8. `include/drivers/serial/uart16550.h`

- **Header**: `include/drivers/serial/uart16550.h`
- **Implementation**: `src/drivers/serial/uart16550.c`
- **Subsystem**: Hardware Drivers
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_UART16550_H
#define MCK_UART16550_H

#include "core.h"

typedef struct {
    unsigned short base_port;
} mck_uart16550;

void mck_uart16550_init(mck_uart16550 *u, unsigned short base_port);
void mck_uart16550_putc(mck_uart16550 *u, char c);
void mck_uart16550_write(mck_uart16550 *u, const char *s);

#endif
```

#### Integration & Safety Notes

Compile `src/drivers/serial/uart16550.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 9. `include/input/input.h`

- **Header**: `include/input/input.h`
- **Implementation**: `src/input/input.c`
- **Subsystem**: Hardware Drivers
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef INPUT_H
#define INPUT_H

typedef struct {
    int code;
    int value;
} input_event;

typedef void (*input_handler)(input_event *e);

void input_init(void);
void input_set_handler(input_handler h);
void input_push(int code, int value);
void input_poll(void);

#endif
```

#### Integration & Safety Notes

Compile `src/input/input.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 10. `include/io/io.h`

- **Header**: `include/io/io.h`
- **Implementation**: `src/io/io.c`
- **Subsystem**: Hardware Drivers
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef MCK_IO_H
#define MCK_IO_H

/* Generic I/O abstraction for mck */

typedef unsigned long mck_io_addr;
typedef unsigned long mck_io_val;

typedef mck_io_val (*mck_io_read_fn)(mck_io_addr addr);
typedef void (*mck_io_write_fn)(mck_io_addr addr, mck_io_val value);

void mck_io_set_read(mck_io_read_fn fn);
void mck_io_set_write(mck_io_write_fn fn);

mck_io_val mck_io_read(mck_io_addr addr);
void mck_io_write(mck_io_addr addr, mck_io_val value);

#endif
```

#### Integration & Safety Notes

Compile `src/io/io.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

## Utilities & Data Structures

### 11. `include/bit/bitset.h`

- **Header**: `include/bit/bitset.h`
- **Implementation**: `src/bit/bitset.c`
- **Subsystem**: Utilities & Data Structures
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_BITSET_H
#define MCK_BITSET_H

#include "core.h"

typedef struct mck_bitset {
    mck_u32 *data;
    mck_u32  bit_count;
} mck_bitset;

void mck_bitset_init(mck_bitset *bs, mck_u32 *buffer, mck_u32 bit_count);
void mck_bitset_set(mck_bitset *bs, mck_u32 index);
void mck_bitset_clear(mck_bitset *bs, mck_u32 index);
int  mck_bitset_test(const mck_bitset *bs, mck_u32 index);

#endif
```

#### Integration & Safety Notes

Compile `src/bit/bitset.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 12. `include/buffer/ringbuffer.h`

- **Header**: `include/buffer/ringbuffer.h`
- **Implementation**: `src/buffer/ringbuffer.c`
- **Subsystem**: Utilities & Data Structures
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_RINGBUFFER_H
#define MCK_RINGBUFFER_H

#include "core.h"

typedef struct mck_ringbuffer {
    mck_u8  *data;
    mck_u32 capacity;
    mck_u32 head;
    mck_u32 tail;
    mck_u32 count;
} mck_ringbuffer;

void mck_ringbuffer_init(mck_ringbuffer *rb, mck_u8 *buffer, mck_u32 capacity);
int  mck_ringbuffer_push(mck_ringbuffer *rb, mck_u8 value);
int  mck_ringbuffer_pop(mck_ringbuffer *rb, mck_u8 *out);

#endif
```

#### Integration & Safety Notes

Compile `src/buffer/ringbuffer.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 13. `include/crypto/crc32.h`

- **Header**: `include/crypto/crc32.h`
- **Implementation**: `src/crypto/crc32.c`
- **Subsystem**: Utilities & Data Structures
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef MCK_CRYPTO_CRC32_H
#define MCK_CRYPTO_CRC32_H

/* Minimal CRC32 implementation for mck */

unsigned long mck_crc32(const void *data, unsigned long size);

#endif
```

#### Integration & Safety Notes

Compile `src/crypto/crc32.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 14. `include/event/event.h`

- **Header**: `include/event/event.h`
- **Implementation**: `src/event/event.c`
- **Subsystem**: Utilities & Data Structures
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_EVENT_H
#define MCK_EVENT_H

#include "core.h"

typedef void (*mck_event_handler)(void *userdata);

typedef struct mck_event {
    mck_event_handler handler;
    void             *userdata;
} mck_event;

typedef struct mck_event_queue {
    mck_event *events;
    mck_u32    capacity;
    mck_u32    count;
} mck_event_queue;

void mck_event_queue_init(mck_event_queue *q, mck_event *buffer, mck_u32 capacity);
int  mck_event_push(mck_event_queue *q, mck_event_handler fn, void *userdata);
void mck_event_dispatch(mck_event_queue *q);

#endif
```

#### Integration & Safety Notes

Compile `src/event/event.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 15. `include/math/extra/random.h`

- **Header**: `include/math/extra/random.h`
- **Implementation**: `src/math/extra/random.c`
- **Subsystem**: Utilities & Data Structures
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef MCK_MATH_EXTRA_RANDOM_H
#define MCK_MATH_EXTRA_RANDOM_H

/* Minimal linear congruential generator for mck */

void mck_rand_seed(unsigned long seed);
unsigned long mck_rand_next(void);

#endif
```

#### Integration & Safety Notes

Compile `src/math/extra/random.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 16. `include/math/math.h`

- **Header**: `include/math/math.h`
- **Implementation**: `src/math/math.c`
- **Subsystem**: Utilities & Data Structures
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_MATH_H
#define MCK_MATH_H

#include "core.h"

mck_u32 mck_min_u32(mck_u32 a, mck_u32 b);
mck_u32 mck_max_u32(mck_u32 a, mck_u32 b);
mck_u32 mck_clamp_u32(mck_u32 v, mck_u32 min, mck_u32 max);

#endif
```

#### Integration & Safety Notes

Compile `src/math/math.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 17. `include/table/table.h`

- **Header**: `include/table/table.h`
- **Implementation**: `src/table/table.c`
- **Subsystem**: Utilities & Data Structures
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_TABLE_H
#define MCK_TABLE_H

#include "core.h"

typedef struct mck_table_entry {
    const char *key;
    void       *value;
} mck_table_entry;

typedef struct mck_table {
    mck_table_entry *entries;
    mck_u32 capacity;
} mck_table;

void mck_table_init(mck_table *t, mck_table_entry *buffer, mck_u32 capacity);
int  mck_table_set(mck_table *t, const char *key, void *value);
void *mck_table_get(const mck_table *t, const char *key);

#endif
```

#### Integration & Safety Notes

Compile `src/table/table.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 18. `include/utils/buffer.h`

- **Header**: `include/utils/buffer.h`
- **Implementation**: `src/utils/buffer.c`
- **Subsystem**: Utilities & Data Structures
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef MCK_UTILS_BUFFER_H
#define MCK_UTILS_BUFFER_H

/* Minimal growable byte buffer for mck */

typedef struct {
    unsigned char *data;
    unsigned long size;
    unsigned long capacity;
} mck_buffer;

void mck_buffer_init(mck_buffer *b, void *storage, unsigned long capacity);
int mck_buffer_push(mck_buffer *b, unsigned char value);

#endif
```

#### Integration & Safety Notes

Compile `src/utils/buffer.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 19. `include/utils/format.h`

- **Header**: `include/utils/format.h`
- **Implementation**: `src/utils/format.c`
- **Subsystem**: Utilities & Data Structures
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef MCK_UTILS_FORMAT_H
#define MCK_UTILS_FORMAT_H

/* Minimal integer-to-string formatting for mck */

char *mck_format_u32(char *buf, unsigned long value);
char *mck_format_hex_u32(char *buf, unsigned long value);

#endif
```

#### Integration & Safety Notes

Compile `src/utils/format.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 20. `include/utils/list.h`

- **Header**: `include/utils/list.h`
- **Implementation**: `src/utils/list.c`
- **Subsystem**: Utilities & Data Structures
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_LIST_H
#define MCK_LIST_H

#include "core.h"

typedef struct mck_list {
    void   **items;
    mck_u32 capacity;
    mck_u32 count;
} mck_list;

void mck_list_init(mck_list *list, void **buffer, mck_u32 capacity);
mck_result mck_list_push(mck_list *list, void *item);

#endif
```

#### Integration & Safety Notes

Compile `src/utils/list.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 21. `include/utils/mem.h`

- **Header**: `include/utils/mem.h`
- **Implementation**: `src/utils/mem.c`
- **Subsystem**: Utilities & Data Structures
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_MEM_H
#define MCK_MEM_H

#include "core.h"

/* Simple memory operations */
void mck_mem_set(void *ptr, mck_u8 value, mck_u32 size);
void mck_mem_copy(void *dst, const void *src, mck_u32 size);

/* Minimal arena allocator */
typedef struct mck_arena {
    mck_u8  *base;
    mck_u32  size;
    mck_u32  offset;
} mck_arena;

void mck_arena_init(mck_arena *arena, void *buffer, mck_u32 size);
void *mck_arena_alloc(mck_arena *arena, mck_u32 size);

#endif
```

#### Integration & Safety Notes

Compile `src/utils/mem.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 22. `include/utils/string.h`

- **Header**: `include/utils/string.h`
- **Implementation**: `src/utils/string.c`
- **Subsystem**: Utilities & Data Structures
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_STRING_H
#define MCK_STRING_H

#include "core.h"

mck_u32 mck_str_len(const char *s);
int     mck_str_cmp(const char *a, const char *b);

#endif
```

#### Integration & Safety Notes

Compile `src/utils/string.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

## Boot & Firmware

### 23. `include/boot/multiboot2.h`

- **Header**: `include/boot/multiboot2.h`
- **Implementation**: `src/boot/multiboot2.c`
- **Subsystem**: Boot & Firmware
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_BOOT_MULTIBOOT2_H
#define MCK_BOOT_MULTIBOOT2_H

#include "core.h"

#define MCK_MB2_MAGIC          0x36D76289UL
#define MCK_MB2_TAG_END        0UL
#define MCK_MB2_TAG_CMDLINE    1UL
#define MCK_MB2_TAG_MMAP       6UL
#define MCK_MB2_TAG_FRAMEBUF   8UL

typedef struct mck_mb2_tag {
    mck_u32 type;
    mck_u32 size;
} mck_mb2_tag;

typedef void (*mck_mb2_tag_fn)(const mck_mb2_tag *tag, void *ctx);

/* Validates the Multiboot2 bootloader magic value. */
int        mck_mb2_check_magic(mck_u32 magic);

/* Iterates over all tags in a Multiboot2 info structure and invokes callback for each. */
mck_result mck_mb2_parse(const void *mbi_addr, mck_mb2_tag_fn callback, void *ctx);

/* Finds the first Multiboot2 tag with the given type, or returns 0 if not found. */
const mck_mb2_tag *mck_mb2_find_tag(const void *mbi_addr, mck_u32 tag_type);

#endif
```

#### Defined Constants / Macros

- `#define MCK_MB2_MAGIC          0x36D76289UL`
- `#define MCK_MB2_TAG_END        0UL`
- `#define MCK_MB2_TAG_CMDLINE    1UL`
- `#define MCK_MB2_TAG_MMAP       6UL`
- `#define MCK_MB2_TAG_FRAMEBUF   8UL`

#### Integration & Safety Notes

Compile `src/boot/multiboot2.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

## Diagnostics & Config

### 24. `include/config/config.h`

- **Header**: `include/config/config.h`
- **Implementation**: `src/config/config.c`
- **Subsystem**: Diagnostics & Config
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_CONFIG_H
#define MCK_CONFIG_H

#include "core.h"

typedef struct mck_config {
    const char *project_name;
    mck_u32     version_major;
    mck_u32     version_minor;
    mck_u32     version_patch;
} mck_config;

void mck_config_set(const mck_config *cfg);
const mck_config *mck_config_get(void);

#endif
```

#### Integration & Safety Notes

Compile `src/config/config.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 25. `include/debug/assert.h`

- **Header**: `include/debug/assert.h`
- **Implementation**: `src/debug/assert.c`
- **Subsystem**: Diagnostics & Config
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_ASSERT_H
#define MCK_ASSERT_H

#include "core.h"

void mck_assert(int condition, const char *message);

#endif
```

#### Integration & Safety Notes

Compile `src/debug/assert.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 26. `include/debug/panic.h`

- **Header**: `include/debug/panic.h`
- **Implementation**: Header-only or externally provided
- **Subsystem**: Diagnostics & Config
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef KERNEL_PANIC_H
#define KERNEL_PANIC_H

void kernel_panic(const char *msg);

#endif
```

#### Integration & Safety Notes

Include `include/debug/panic.h` directly in your translation unit with `-I include`. If this interface delegates to user-supplied callbacks or assembly stubs, initialize them before invoking the module.

---

### 27. `include/log/log.h`

- **Header**: `include/log/log.h`
- **Implementation**: `src/log/log.c`
- **Subsystem**: Diagnostics & Config
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_LOG_H
#define MCK_LOG_H

#include "core.h"

typedef enum mck_log_level {
    MCK_LOG_INFO,
    MCK_LOG_WARN,
    MCK_LOG_ERROR
} mck_log_level;

void mck_log_set_callback(mck_log_fn fn);
void mck_log_msg(mck_log_level level, const char *msg);

#endif
```

#### Integration & Safety Notes

Compile `src/log/log.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

## Console & Display

### 28. `include/console/console.h`

- **Header**: `include/console/console.h`
- **Implementation**: `src/console/console.c`
- **Subsystem**: Console & Display
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef MCK_CONSOLE_H
#define MCK_CONSOLE_H

/* Minimal console abstraction for mck */

typedef void (*mck_console_write_fn)(const char *text);
typedef void (*mck_console_clear_fn)(void);

void mck_console_set_write(mck_console_write_fn fn);
void mck_console_set_clear(mck_console_clear_fn fn);

void mck_console_write(const char *text);
void mck_console_clear(void);

#endif
```

#### Integration & Safety Notes

Compile `src/console/console.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 29. `include/console/vga.h`

- **Header**: `include/console/vga.h`
- **Implementation**: `src/console/vga.c`
- **Subsystem**: Console & Display
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_CONSOLE_VGA_H
#define MCK_CONSOLE_VGA_H

#include "core.h"

void mck_console_vga_init(mck_u16 *buffer, mck_u32 cols, mck_u32 rows);
void mck_console_vga_set_color(mck_u8 fg, mck_u8 bg);

#endif
```

#### Integration & Safety Notes

Compile `src/console/vga.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 30. `include/graphics/graphics.h`

- **Header**: `include/graphics/graphics.h`
- **Implementation**: `src/graphics/graphics.c`
- **Subsystem**: Console & Display
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef GRAPHICS_H
#define GRAPHICS_H

typedef struct {
    void *buffer;
    unsigned long width;
    unsigned long height;
    unsigned long pitch;
} gfx_surface;

void gfx_set_surface(gfx_surface *s);
void gfx_putpixel(unsigned long x, unsigned long y, unsigned long color);
void gfx_clear(unsigned long color);

#endif
```

#### Integration & Safety Notes

Compile `src/graphics/graphics.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 31. `include/gui/gui.h`

- **Header**: `include/gui/gui.h`
- **Implementation**: `src/gui/gui.c`
- **Subsystem**: Console & Display
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef GUI_H
#define GUI_H

typedef struct {
    void *buffer;
    unsigned long width;
    unsigned long height;
    unsigned long pitch;
} gui_surface;

void gui_set_surface(gui_surface *s);
void gui_fill_rect(unsigned long x, unsigned long y, unsigned long w, unsigned long h, unsigned long color);
void gui_blit(unsigned long x, unsigned long y, const void *src, unsigned long w, unsigned long h);

#endif
```

#### Integration & Safety Notes

Compile `src/gui/gui.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 32. `include/tty/tty.h`

- **Header**: `include/tty/tty.h`
- **Implementation**: `src/tty/tty.c`
- **Subsystem**: Console & Display
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef MCK_TTY_H
#define MCK_TTY_H

/* Minimal TTY abstraction for mck */

typedef void (*mck_tty_write_fn)(const char *text);
typedef void (*mck_tty_putc_fn)(char c);

void mck_tty_set_write(mck_tty_write_fn fn);
void mck_tty_set_putc(mck_tty_putc_fn fn);

void mck_tty_write(const char *text);
void mck_tty_putc(char c);

#endif
```

#### Integration & Safety Notes

Compile `src/tty/tty.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

## Core Foundation

### 33. `include/core.h`

- **Header**: `include/core.h`
- **Implementation**: Header-only or externally provided
- **Subsystem**: Core Foundation
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef CORE_H
#define CORE_H

/* Basic fixed-size types (C89-compatible) */
typedef unsigned char  mck_u8;
typedef unsigned short mck_u16;
typedef unsigned long  mck_u32;

/* Generic result codes */
typedef enum mck_result {
    MCK_OK = 0,
    MCK_ERROR = 1,
    MCK_INVALID_ARGUMENT = 2,
    MCK_OUT_OF_SPACE = 3
} mck_result;

/* Logging callback type */
typedef void (*mck_log_fn)(const char *message);

/* Core API */
void        core_init(void);
int         core_is_ready(void);
void        core_set_logger(mck_log_fn logger);
void        core_log(const char *message);

#endif
```

#### Integration & Safety Notes

Include `include/core.h` directly in your translation unit with `-I include`. If this interface delegates to user-supplied callbacks or assembly stubs, initialize them before invoking the module.

---

### 34. `include/drivers.h`

- **Header**: `include/drivers.h`
- **Implementation**: Header-only or externally provided
- **Subsystem**: Core Foundation
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef DRIVERS_H
#define DRIVERS_H

#include "core.h"

/* Driver init function type */
typedef mck_result (*mck_driver_init_fn)(void);

/* Driver descriptor */
typedef struct mck_driver {
    const char           *name;
    mck_driver_init_fn    init;
} mck_driver;

/* Public API */
mck_result drivers_register(const mck_driver *driver);
mck_result drivers_init_all(void);

#endif
```

#### Integration & Safety Notes

Include `include/drivers.h` directly in your translation unit with `-I include`. If this interface delegates to user-supplied callbacks or assembly stubs, initialize them before invoking the module.

---

### 35. `include/modules.h`

- **Header**: `include/modules.h`
- **Implementation**: Header-only or externally provided
- **Subsystem**: Core Foundation
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MODULES_H
#define MODULES_H

#include "core.h"

/* Module init function type */
typedef mck_result (*mck_module_init_fn)(void);

/* Module descriptor */
typedef struct mck_module {
    const char            *name;
    mck_module_init_fn     init;
} mck_module;

/* Public API */
mck_result modules_register(const mck_module *module);
mck_result modules_init_all(void);

#endif
```

#### Integration & Safety Notes

Include `include/modules.h` directly in your translation unit with `-I include`. If this interface delegates to user-supplied callbacks or assembly stubs, initialize them before invoking the module.

---

## Storage & Filesystems

### 36. `include/fs/fs.h`

- **Header**: `include/fs/fs.h`
- **Implementation**: `src/fs/fs.c`
- **Subsystem**: Storage & Filesystems
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef MCK_FS_H
#define MCK_FS_H

/* Minimal filesystem abstraction for mck */

typedef void *mck_fs_handle;

typedef mck_fs_handle (*mck_fs_open_fn)(const char *path);
typedef long (*mck_fs_read_fn)(mck_fs_handle h, void *buffer, long size);
typedef long (*mck_fs_write_fn)(mck_fs_handle h, const void *buffer, long size);
typedef void (*mck_fs_close_fn)(mck_fs_handle h);

void mck_fs_set_open(mck_fs_open_fn fn);
void mck_fs_set_read(mck_fs_read_fn fn);
void mck_fs_set_write(mck_fs_write_fn fn);
void mck_fs_set_close(mck_fs_close_fn fn);

mck_fs_handle mck_fs_open(const char *path);
long mck_fs_read(mck_fs_handle h, void *buffer, long size);
long mck_fs_write(mck_fs_handle h, const void *buffer, long size);
void mck_fs_close(mck_fs_handle h);

#endif
```

#### Integration & Safety Notes

Compile `src/fs/fs.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 37. `include/storage/ramfs.h`

- **Header**: `include/storage/ramfs.h`
- **Implementation**: `src/storage/ramfs.c`
- **Subsystem**: Storage & Filesystems
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef STORAGE_RAMFS_H
#define STORAGE_RAMFS_H

typedef struct {
    const char *name;
    const void *data;
    unsigned long size;
} ramfs_file;

void ramfs_init(ramfs_file *files, unsigned long count);
const ramfs_file *ramfs_get(const char *name);

#endif
```

#### Integration & Safety Notes

Compile `src/storage/ramfs.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 38. `include/storage/vramfs/m_vramfs.h`

- **Header**: `include/storage/vramfs/m_vramfs.h`
- **Implementation**: `src/storage/vramfs/m_vramfs.c`
- **Subsystem**: Storage & Filesystems
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef STORAGE_VRAMFS_M_VRAMFS_H
#define STORAGE_VRAMFS_M_VRAMFS_H

typedef struct {
    const char *name;
    unsigned long offset;
    unsigned long size;
} vramfs_file;

typedef struct {
    unsigned char *vram;
    unsigned long capacity;
    unsigned long used;
    vramfs_file *files;
    unsigned long file_capacity;
    unsigned long file_count;
} vramfs;

void vramfs_init(vramfs *fs,
                 void *vram,
                 unsigned long capacity,
                 vramfs_file *files,
                 unsigned long file_capacity);

int vramfs_create(vramfs *fs,
                  const char *name,
                  const void *data,
                  unsigned long size);

int vramfs_delete(vramfs *fs, const char *name);
int vramfs_write(vramfs *fs, const char *name, const void *data, unsigned long size);
int vramfs_truncate(vramfs *fs, const char *name, unsigned long new_size);

#endif
```

#### Integration & Safety Notes

Compile `src/storage/vramfs/m_vramfs.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 39. `include/storage/vramfs/q_vramfs.h`

- **Header**: `include/storage/vramfs/q_vramfs.h`
- **Implementation**: `src/storage/vramfs/q_vramfs.c`
- **Subsystem**: Storage & Filesystems
- **Includes**: `"storage/vramfs/m_vramfs.h"`

#### Public Declarations

```c
#ifndef STORAGE_VRAMFS_Q_VRAMFS_H
#define STORAGE_VRAMFS_Q_VRAMFS_H

#include "storage/vramfs/m_vramfs.h"

const vramfs_file *vramfs_find(vramfs *fs, const char *name);

unsigned long vramfs_file_count(vramfs *fs);
unsigned long vramfs_used(vramfs *fs);
unsigned long vramfs_free(vramfs *fs);

#endif
```

#### Integration & Safety Notes

Compile `src/storage/vramfs/q_vramfs.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 40. `include/vfs/vfs.h`

- **Header**: `include/vfs/vfs.h`
- **Implementation**: `src/vfs/vfs.c`
- **Subsystem**: Storage & Filesystems
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef MCK_VFS_H
#define MCK_VFS_H

/* Minimal VFS abstraction for mck */

typedef struct mck_vfs_node mck_vfs_node;

struct mck_vfs_node {
    const char *name;
    mck_vfs_node *parent;
    void *userdata;
};

typedef mck_vfs_node *(*mck_vfs_lookup_fn)(mck_vfs_node *root,
                                           const char *path);

void mck_vfs_set_root(mck_vfs_node *root);
void mck_vfs_set_lookup(mck_vfs_lookup_fn fn);

mck_vfs_node *mck_vfs_root(void);
mck_vfs_node *mck_vfs_lookup(const char *path);

#endif
```

#### Integration & Safety Notes

Compile `src/vfs/vfs.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

## Memory Management

### 41. `include/mm/freelist.h`

- **Header**: `include/mm/freelist.h`
- **Implementation**: `src/mm/freelist.c`
- **Subsystem**: Memory Management
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_MM_FREELIST_H
#define MCK_MM_FREELIST_H

#include "core.h"

typedef struct mck_fl_block {
    unsigned long        size;
    int                  free;
    struct mck_fl_block *next;
} mck_fl_block;

typedef struct mck_freelist {
    mck_fl_block  *head;
    unsigned long  total_size;
    unsigned long  free_size;
} mck_freelist;

/* Initializes a free-list allocator over a caller-provided memory buffer. */
mck_result    mck_freelist_init(mck_freelist *fl, void *buffer, unsigned long size);

/* Allocates an aligned memory block of the requested size, or returns 0 on failure. */
void         *mck_freelist_alloc(mck_freelist *fl, unsigned long size);

/* Frees a previously allocated block and coalesces adjacent free blocks. */
void          mck_freelist_free(mck_freelist *fl, void *ptr);

/* Returns the number of currently free bytes (excluding block headers). */
unsigned long mck_freelist_free_bytes(const mck_freelist *fl);

#endif
```

#### Integration & Safety Notes

Compile `src/mm/freelist.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 42. `include/mm/heap.h`

- **Header**: `include/mm/heap.h`
- **Implementation**: `src/mm/heap.c`
- **Subsystem**: Memory Management
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef MCK_MM_HEAP_H
#define MCK_MM_HEAP_H

typedef struct {
    unsigned char *base;
    unsigned long size;
    unsigned long used;
} mck_heap;

void mck_heap_init(mck_heap *h, void *buffer, unsigned long size);
void *mck_heap_alloc(mck_heap *h, unsigned long size, unsigned long align);
void mck_heap_reset(mck_heap *h);

#endif
```

#### Integration & Safety Notes

Compile `src/mm/heap.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 43. `include/mm/mm.h`

- **Header**: `include/mm/mm.h`
- **Implementation**: `src/mm/mm.c`
- **Subsystem**: Memory Management
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef MCK_MM_H
#define MCK_MM_H

/* Minimal bump allocator for mck */

typedef struct {
    unsigned char *base;
    unsigned long size;
    unsigned long offset;
} mck_bump;

void mck_bump_init(mck_bump *b, void *buffer, unsigned long size);
void *mck_bump_alloc(mck_bump *b, unsigned long size);

#endif
```

#### Integration & Safety Notes

Compile `src/mm/mm.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 44. `include/mm/pmm.h`

- **Header**: `include/mm/pmm.h`
- **Implementation**: `src/mm/pmm.c`
- **Subsystem**: Memory Management
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_MM_PMM_H
#define MCK_MM_PMM_H

#include "core.h"

#define MCK_PAGE_SIZE 4096UL

typedef struct mck_pmm {
    mck_u32 *bitmap;
    mck_u32  page_count;
    mck_u32  free_pages;
} mck_pmm;

/* Initializes the physical page frame allocator with all pages marked used. */
void    mck_pmm_init(mck_pmm *pmm, mck_u32 *bitmap, mck_u32 page_count);

/* Marks a single page frame as free. */
void    mck_pmm_mark_free(mck_pmm *pmm, mck_u32 page_index);

/* Marks a single page frame as used. */
void    mck_pmm_mark_used(mck_pmm *pmm, mck_u32 page_index);

/* Allocates one free page frame and returns its index, or (mck_u32)-1 on failure. */
mck_u32 mck_pmm_alloc_page(mck_pmm *pmm);

/* Frees a previously allocated page frame. */
void    mck_pmm_free_page(mck_pmm *pmm, mck_u32 page_index);

/* Returns the number of currently free page frames. */
mck_u32 mck_pmm_free_count(const mck_pmm *pmm);

#endif
```

#### Defined Constants / Macros

- `#define MCK_PAGE_SIZE 4096UL`

#### Integration & Safety Notes

Compile `src/mm/pmm.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 45. `include/mm/vmm.h`

- **Header**: `include/mm/vmm.h`
- **Implementation**: `src/mm/vmm.c`
- **Subsystem**: Memory Management
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_MM_VMM_H
#define MCK_MM_VMM_H

#include "core.h"

#define MCK_VMM_PRESENT  (1UL << 0)
#define MCK_VMM_WRITABLE (1UL << 1)
#define MCK_VMM_USER     (1UL << 2)
#define MCK_VMM_WT       (1UL << 3)
#define MCK_VMM_NOCACHE  (1UL << 4)
#define MCK_VMM_PAGE_SIZE 4096UL

typedef void *(*mck_vmm_alloc_frame_fn)(void *ctx);
typedef void  (*mck_vmm_free_frame_fn)(void *ctx, void *phys_addr);

typedef struct mck_vmm {
    unsigned long         *root_table;
    mck_vmm_alloc_frame_fn alloc_frame;
    mck_vmm_free_frame_fn  free_frame;
    void                  *ctx;
} mck_vmm;

/* Initializes a portable 2-level page table manager (1024 entries per level). */
mck_result mck_vmm_init(mck_vmm *vmm, unsigned long *root_table,
                        mck_vmm_alloc_frame_fn alloc_frame,
                        mck_vmm_free_frame_fn free_frame,
                        void *ctx);

/* Maps a virtual page address to a physical page address with the given flags. */
mck_result mck_vmm_map(mck_vmm *vmm, unsigned long virt, unsigned long phys, unsigned long flags);

/* Unmaps a virtual page address and returns MCK_OK on success. */
mck_result mck_vmm_unmap(mck_vmm *vmm, unsigned long virt);

/* Translates a virtual address to its mapped physical address, returning 0 if unmapped. */
int        mck_vmm_translate(const mck_vmm *vmm, unsigned long virt, unsigned long *out_phys);

#endif
```

#### Defined Constants / Macros

- `#define MCK_VMM_PRESENT  (1UL << 0)`
- `#define MCK_VMM_WRITABLE (1UL << 1)`
- `#define MCK_VMM_USER     (1UL << 2)`
- `#define MCK_VMM_WT       (1UL << 3)`
- `#define MCK_VMM_NOCACHE  (1UL << 4)`
- `#define MCK_VMM_PAGE_SIZE 4096UL`

#### Integration & Safety Notes

Compile `src/mm/vmm.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

## Networking & Time

### 46. `include/net/net.h`

- **Header**: `include/net/net.h`
- **Implementation**: `src/net/net.c`
- **Subsystem**: Networking & Time
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef NET_H
#define NET_H

typedef struct {
    unsigned char *data;
    unsigned long size;
} net_packet;

typedef void (*net_rx_handler)(net_packet *p);

void net_init(void);
void net_set_rx_handler(net_rx_handler h);
void net_send(const void *data, unsigned long size);
void net_receive(const void *data, unsigned long size);
void net_poll(void);

#endif
```

#### Integration & Safety Notes

Compile `src/net/net.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 47. `include/time/time.h`

- **Header**: `include/time/time.h`
- **Implementation**: `src/time/time.c`
- **Subsystem**: Networking & Time
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_TIME_H
#define MCK_TIME_H

#include "core.h"

/* Time unit: 1 tick = user-defined duration (ms or arbitrary) */

void     mck_time_init(mck_u32 tick_ms);
void     mck_time_tick(void);
mck_u32  mck_time_ticks(void);
mck_u32  mck_time_ms(void);
mck_u32  mck_time_seconds(void);

#endif
```

#### Integration & Safety Notes

Compile `src/time/time.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

## Shell & Interaction

### 48. `include/shell/shell.h`

- **Header**: `include/shell/shell.h`
- **Implementation**: `src/shell/shell.c`
- **Subsystem**: Shell & Interaction
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_SHELL_SHELL_H
#define MCK_SHELL_SHELL_H

#include "core.h"

#define MCK_MAX_SHELL_CMDS 32

typedef int (*mck_shell_fn)(int argc, const char **argv);

typedef struct mck_shell_cmd {
    const char  *name;
    const char  *help;
    mck_shell_fn handler;
} mck_shell_cmd;

/* Initializes the kernel shell command table. */
void       mck_shell_init(void);

/* Registers a shell command handler. */
mck_result mck_shell_register(const char *name, const char *help, mck_shell_fn handler);

/* Executes a registered command by name with the given arguments. */
int        mck_shell_exec(const char *name, int argc, const char **argv);

#endif
```

#### Defined Constants / Macros

- `#define MCK_MAX_SHELL_CMDS 32`

#### Integration & Safety Notes

Compile `src/shell/shell.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

## CPU, Interrupts & Kernel Services

### 49. `include/sys/gdt.h`

- **Header**: `include/sys/gdt.h`
- **Implementation**: `src/sys/gdt.c`
- **Subsystem**: CPU, Interrupts & Kernel Services
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_SYS_GDT_H
#define MCK_SYS_GDT_H

#include "core.h"

typedef struct mck_gdt_entry {
    mck_u16 limit_low;
    mck_u16 base_low;
    mck_u8  base_middle;
    mck_u8  access;
    mck_u8  granularity;
    mck_u8  base_high;
} mck_gdt_entry;

/* Encodes a single 8-byte GDT descriptor entry. */
mck_result mck_gdt_set_entry(mck_gdt_entry *entries, mck_u32 count, mck_u32 index,
                             mck_u32 base, mck_u32 limit, mck_u8 access, mck_u8 gran);

/* Populates a standard 5-entry flat GDT (null, kernel code/data, user code/data). */
mck_result mck_gdt_init_flat(mck_gdt_entry *entries, mck_u32 count);

#endif
```

#### Integration & Safety Notes

Compile `src/sys/gdt.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 50. `include/sys/idt.h`

- **Header**: `include/sys/idt.h`
- **Implementation**: `src/sys/idt.c`
- **Subsystem**: CPU, Interrupts & Kernel Services
- **Includes**: `"core.h"`

#### Public Declarations

```c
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
```

#### Defined Constants / Macros

- `#define MCK_IDT_ENTRIES 256`

#### Integration & Safety Notes

Compile `src/sys/idt.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 51. `include/sys/ipc.h`

- **Header**: `include/sys/ipc.h`
- **Implementation**: `src/sys/ipc.c`
- **Subsystem**: CPU, Interrupts & Kernel Services
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_SYS_IPC_H
#define MCK_SYS_IPC_H

#include "core.h"

typedef struct mck_ipc_msg {
    mck_u32       sender;
    mck_u32       receiver;
    mck_u32       type;
    unsigned long payload;
} mck_ipc_msg;

typedef struct mck_ipc_queue {
    mck_ipc_msg *items;
    mck_u32      capacity;
    mck_u32      head;
    mck_u32      tail;
    mck_u32      count;
} mck_ipc_queue;

/* Initializes an IPC message queue backed by a caller-provided array. */
void       mck_ipc_init(mck_ipc_queue *q, mck_ipc_msg *buffer, mck_u32 capacity);

/* Enqueues a message; returns MCK_OUT_OF_SPACE if the queue is full. */
mck_result mck_ipc_send(mck_ipc_queue *q, const mck_ipc_msg *msg);

/* Dequeues the oldest message into out; returns 1 if a message was received, 0 if empty. */
int        mck_ipc_recv(mck_ipc_queue *q, mck_ipc_msg *out);

#endif
```

#### Integration & Safety Notes

Compile `src/sys/ipc.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 52. `include/sys/pic.h`

- **Header**: `include/sys/pic.h`
- **Implementation**: `src/sys/pic.c`
- **Subsystem**: CPU, Interrupts & Kernel Services
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_SYS_PIC_H
#define MCK_SYS_PIC_H

#include "core.h"

/* Remaps the master and slave 8259 PICs to the given interrupt vector offsets. */
void mck_pic_remap(mck_u8 offset1, mck_u8 offset2);

/* Sends End-of-Interrupt (EOI) for the given IRQ line (0-15). */
void mck_pic_eoi(mck_u8 irq);

/* Masks (disables) the specified IRQ line (0-15). */
void mck_pic_mask(mck_u8 irq);

/* Unmasks (enables) the specified IRQ line (0-15). */
void mck_pic_unmask(mck_u8 irq);

#endif
```

#### Integration & Safety Notes

Compile `src/sys/pic.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 53. `include/sys/pit.h`

- **Header**: `include/sys/pit.h`
- **Implementation**: `src/sys/pit.c`
- **Subsystem**: CPU, Interrupts & Kernel Services
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_SYS_PIT_H
#define MCK_SYS_PIT_H

#include "core.h"

/* Configures the 8253/8254 PIT channel 0 to fire at the requested frequency in Hz. */
void mck_pit_init(mck_u32 frequency_hz);

#endif
```

#### Integration & Safety Notes

Compile `src/sys/pit.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 54. `include/sys/sched.h`

- **Header**: `include/sys/sched.h`
- **Implementation**: `src/sys/sched.c`
- **Subsystem**: CPU, Interrupts & Kernel Services
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_SYS_SCHED_H
#define MCK_SYS_SCHED_H

#include "core.h"

#define MCK_MAX_TASKS 32

typedef enum mck_task_state {
    MCK_TASK_UNUSED = 0,
    MCK_TASK_READY = 1,
    MCK_TASK_RUNNING = 2,
    MCK_TASK_BLOCKED = 3
} mck_task_state;

typedef void (*mck_task_fn)(void *arg);

typedef struct mck_task {
    mck_u32        id;
    mck_task_state state;
    mck_task_fn    entry;
    void          *arg;
} mck_task;

/* Initializes the cooperative round-robin task scheduler. */
void       mck_sched_init(void);

/* Registers a new task and returns its task ID, or (mck_u32)-1 if full. */
mck_u32    mck_sched_add(mck_task_fn entry, void *arg);

/* Blocks the task with the given ID. */
mck_result mck_sched_block(mck_u32 task_id);

/* Unblocks a previously blocked task. */
mck_result mck_sched_unblock(mck_u32 task_id);

/* Runs the next ready task in round-robin order. */
void       mck_sched_tick(void);

/* Returns the currently running task ID, or (mck_u32)-1 if none. */
mck_u32    mck_sched_current(void);

#endif
```

#### Defined Constants / Macros

- `#define MCK_MAX_TASKS 32`

#### Integration & Safety Notes

Compile `src/sys/sched.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 55. `include/sys/spinlock.h`

- **Header**: `include/sys/spinlock.h`
- **Implementation**: `src/sys/spinlock.c`
- **Subsystem**: CPU, Interrupts & Kernel Services
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_SYS_SPINLOCK_H
#define MCK_SYS_SPINLOCK_H

#include "core.h"

typedef struct mck_spinlock {
    volatile unsigned long locked;
} mck_spinlock;

/* Initializes a spinlock in the unlocked state. */
void mck_spinlock_init(mck_spinlock *lock);

/* Attempts to acquire the spinlock without blocking; returns 1 on success, 0 if held. */
int  mck_spinlock_try_lock(mck_spinlock *lock);

/* Spins until the spinlock is acquired. */
void mck_spinlock_lock(mck_spinlock *lock);

/* Releases a previously acquired spinlock. */
void mck_spinlock_unlock(mck_spinlock *lock);

#endif
```

#### Integration & Safety Notes

Compile `src/sys/spinlock.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 56. `include/sys/sys.h`

- **Header**: `include/sys/sys.h`
- **Implementation**: `src/sys/sys.c`
- **Subsystem**: CPU, Interrupts & Kernel Services
- **Includes**: None (self-contained)

#### Public Declarations

```c
#ifndef MCK_SYS_H
#define MCK_SYS_H

/* Minimal system abstraction for mck */

typedef void (*mck_sys_halt_fn)(void);
typedef void (*mck_sys_reboot_fn)(void);
typedef void (*mck_sys_sleep_fn)(unsigned long ms);

void mck_sys_set_halt(mck_sys_halt_fn fn);
void mck_sys_set_reboot(mck_sys_reboot_fn fn);
void mck_sys_set_sleep(mck_sys_sleep_fn fn);

void mck_sys_halt(void);
void mck_sys_reboot(void);
void mck_sys_sleep(unsigned long ms);

#endif
```

#### Integration & Safety Notes

Compile `src/sys/sys.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

### 57. `include/sys/syscall.h`

- **Header**: `include/sys/syscall.h`
- **Implementation**: `src/sys/syscall.c`
- **Subsystem**: CPU, Interrupts & Kernel Services
- **Includes**: `"core.h"`

#### Public Declarations

```c
#ifndef MCK_SYS_SYSCALL_H
#define MCK_SYS_SYSCALL_H

#include "core.h"

#define MCK_MAX_SYSCALLS 64

typedef long (*mck_syscall_fn)(unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3);

/* Initializes the system call dispatch table. */
void       mck_syscall_init(void);

/* Registers a handler for the given system call number. */
mck_result mck_syscall_register(mck_u32 num, mck_syscall_fn fn);

/* Dispatches a system call by number, returning -1 if unregistered. */
long       mck_syscall_dispatch(mck_u32 num, unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3);

#endif
```

#### Defined Constants / Macros

- `#define MCK_MAX_SYSCALLS 64`

#### Integration & Safety Notes

Compile `src/sys/syscall.c` with `-std=c89 -ffreestanding -I include` and link the resulting object file into your kernel or hosted test binary. Always check return values (`mck_result` or null pointers) before using returned resources.

---

