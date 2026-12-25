# Security Policy

## 1. Supported Versions

`mck` (Minimal Core Kit) is a freestanding OS foundation kit. Security patches, hardening improvements, and bug fixes are actively maintained on the `main` branch.

| Version / Branch | Supported | Security Updates | Notes |
| --- | --- | --- | --- |
| `main` | Yes | Yes | Active development and all security fixes |
| Tagged releases (latest) | Yes | Backported | Critical fixes backported when applicable |
| Older snapshots / forks | No | No | Upgrade to `main` before reporting |

---

## 2. Reporting a Vulnerability

If you discover a security vulnerability in `mck` (such as an integer overflow, out-of-bounds memory access, uninitialized pointer dereference, race condition in interrupt/scheduler code, or privilege boundary bypass):

1. **Do not** open a public GitHub issue, pull request, or discussion containing exploit details or proof-of-concept payloads.
2. **Report privately** via GitHub Security Advisories:
   `https://github.com/BuildIso/mck/security/advisories`
3. **Include the following details** to help us reproduce and fix the issue quickly:
   - Affected file(s), function(s), and line numbers
   - Target architecture (`x86`, `x86_64`, or `hosted`) and compiler version/flags
   - Minimal reproduction steps or freestanding test case
   - Expected behavior vs. actual behavior
   - Potential impact (e.g., kernel panic, arbitrary write, information leak, privilege escalation)

### Disclosure Timeline
- **Within 48 hours**: Initial acknowledgment of your report.
- **Within 7 days**: Triage, severity assessment, and confirmation of affected components.
- **Within 30 days**: Patch development, testing, and coordinated public disclosure.

---

## 3. Threat Model

`mck` is designed to run in **Ring 0 (kernel space)** or **hosted user space** for testing.

### In-Scope Threats
- **Memory corruption** in kernel allocators (`mck_bump`, `mck_heap`, `mck_arena`, `mck_freelist`, `mck_pmm`).
- **Integer overflow / wraparound** in size, offset, or alignment calculations.
- **Out-of-bounds access** in fixed-size containers (`mck_ringbuffer`, `mck_bitset`, `mck_list`, `mck_table`, `mck_event_queue`, `mck_ipc_queue`).
- **Null pointer dereferences** on public API boundaries.
- **Unvalidated boot input** in `mck_mb2_parse` and `mck_mb2_find_tag` (malformed tag sizes, truncated headers).
- **Privilege & interrupt boundary bugs** in `mck_gdt_*`, `mck_idt_*`, `mck_pic_*`, `mck_pit_*`, and `mck_syscall_dispatch`.

### Out-of-Scope Threats
- Physical hardware attacks (DMA, cold boot, Rowhammer).
- Vulnerabilities in third-party bootloaders (GRUB, Limine), emulators (QEMU), or host compilers.
- Bugs in user-written kernel code that bypasses `mck` validation (e.g., passing unvalidated userland pointers directly to kernel functions).

---

## 4. Security Architecture & Guarantees

### 4.1 Freestanding C89 & Zero Hidden Dependencies
- All kernel modules compile with `-std=c89 -ffreestanding -nostdlib`.
- No hidden `malloc`, `free`, `printf`, or `libc` assumptions exist inside `src/` (except `src/main.c`, which is strictly a hosted example).
- Predictable memory footprint: every subsystem uses caller-provided buffers or fixed-size static arrays.

### 4.2 Memory Safety & Overflow Protection
- **Null Pointer Validation**: All public APIs validate struct pointers and backing buffer pointers before dereferencing.
- **Overflow-Safe Arithmetic**:
  - `mck_bump_alloc` and `mck_arena_alloc` check `size > capacity - offset` instead of `offset + size > capacity`, preventing 32-bit/64-bit integer wraparound.
  - `mck_heap_alloc` validates that `align` is a power of two (`(a & (a - 1)) == 0`) and guards `mck_heap_align_up` against `ULONG_MAX` wraparound.
  - `mck_freelist_alloc` guards alignment wraparound and splits/coalesces adjacent free blocks cleanly.
- **Safe Initialization**: `mck_pmm_init` marks all physical page frames as **used** by default. Only memory explicitly marked free via `mck_pmm_mark_free` can be allocated, preventing accidental allocation of BIOS, MMIO, or kernel image memory.

### 4.3 Bounds Checking in Data Structures
- `mck_ringbuffer` & `mck_ipc_queue`: Guard against `capacity == 0` (division by zero) and null `out` pointers.
- `mck_bitset`: Enforces `index < bs->bit_count` on `set`, `clear`, and `test`.
- `mck_list` & `mck_event_queue`: Enforce `count < capacity` and validate backing array pointers.
- `mck_table`: Guards against `capacity == 0`, null keys, and uses `unsigned char` in `mck_hash`.
- `mck_str_len` & `mck_str_cmp`: Handle null pointers safely and compare bytes as `unsigned char`.
- `mck_crc32`: Handles null `data` when `size > 0`.

### 4.4 Boot & Hardware Privilege Boundaries
- **Multiboot2 Parser (`boot/multiboot2.c`)**: Verifies `total_size >= 16` and `tag->size >= sizeof(mck_mb2_tag)` before advancing to prevent infinite loops or out-of-bounds reads on malformed bootloader data.
- **GDT & IDT (`sys/gdt.c`, `sys/idt.c`)**: Validate table counts and vector bounds on every entry write and dispatch.
- **8259 PIC (`sys/pic.c`)**: Always remap the PIC (`mck_pic_remap(0x20, 0x28)`) before enabling hardware interrupts (`sti`) so hardware IRQs do not collide with CPU exception vectors `0x00–0x1F`.
- **Syscall Dispatcher (`sys/syscall.c`)**: Validates `num < MCK_MAX_SYSCALLS` and checks for a non-null handler. **Important**: `mck_syscall_dispatch` does not validate userland pointers (`a0..a3`); your kernel's VMM must verify userland address ranges before dereferencing them.

---

## 5. Recommended Compiler & Linker Hardening

When compiling `mck` for your OS kernel, use strict warnings and hardening flags:

```sh
x86_64-elf-gcc -std=c89 -ffreestanding -nostdlib \
    -mno-red-zone \
    -Wall -Wextra -Werror -Wshadow -Wconversion -Wstrict-prototypes \
    -fno-omit-frame-pointer \
    -fno-stack-protector \
    -I include
```

- **Stack Protector**: Use `-fno-stack-protector` unless your kernel initializes a valid `__stack_chk_guard` and implements `__stack_chk_fail(void)`, in which case `-fstack-protector-strong` is recommended.
- **Linker**: Pass `-z noexecstack` to `ld` to ensure the stack is not marked executable.

---

## 6. Integration Security Checklist

- [ ] Exclude `src/main.c` from your kernel build.
- [ ] Mark only usable RAM pages free in `mck_pmm` (exclude kernel `.text`/`.data`/`.bss`, stack, and PMM bitmap).
- [ ] Remap the 8259 PIC before executing `sti`.
- [ ] Validate all userland pointers inside every syscall handler before reading or writing.
- [ ] Compile `x86_64` kernel code with `-mno-red-zone`.
- [ ] Link with `-z noexecstack`.
