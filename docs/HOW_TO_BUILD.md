# How to Build and Run `mck`

This guide provides complete, step-by-step instructions for setting up your toolchain, compiling `mck` in **hosted** or **freestanding** mode, assembling architecture files, linking your kernel, creating a bootable ISO, and debugging in QEMU.

---

## 1. Prerequisites & Toolchain Setup

### 1.1 Hosted Mode (Quick Testing on Host OS)
- **Windows**: Install MSYS2 (`https://www.msys2.org/`), then install GCC:
  ```sh
  pacman -S mingw-w64-x86_64-gcc make
  ```
- **Linux (Debian/Ubuntu)**:
  ```sh
  sudo apt update && sudo apt install -y build-essential gcc
  ```
- **macOS**:
  ```sh
  xcode-select --install
  ```

### 1.2 Freestanding Mode (OS Kernel Development)
You need a **cross-compiler** targeting `x86_64-elf` (or `i686-elf` for 32-bit x86), plus `nasm` and `qemu`:
- **Linux (Debian/Ubuntu)**:
  ```sh
  sudo apt install -y nasm qemu-system-x86 xorriso grub-pc-bin grub-common gdb
  ```
- **Cross-Compiler**: Build or install `x86_64-elf-gcc` and `x86_64-elf-ld` (e.g., via OSDev Wiki's cross-compiler guide or `brew install x86_64-elf-gcc` on macOS).

---

## 2. Hosted Build (Quick Test)

`mck` includes a hosted example in `src/main.c` that uses `<stdio.h>` to demonstrate `core`, `drivers`, and `modules`.

### Using the Build Script
```sh
sh tools/build.sh
./build/mck.exe
```

### Manual Hosted Compilation
```sh
mkdir -p build
gcc -std=c89 -Wall -Wextra -Werror -I include \
    src/main.c \
    src/core/core.c \
    src/drivers/drivers.c \
    src/modules/modules.c \
    -o build/mck
./build/mck
```

Expected output:
```text
[core] initialized
[drivers] registered driver
[modules] registered module
[drivers] initializing all drivers...
[example_driver] init
[drivers] all drivers initialized
[modules] initializing all modules...
[example_module] init
[modules] all modules initialized
mck is ready.
```

---

## 3. Freestanding Build (OS Kernel Integration)

When building an OS kernel, **do not** compile `src/main.c` (it depends on `<stdio.h>`). Instead, compile only the `mck` modules you need with `-ffreestanding -nostdlib`:

```sh
mkdir -p build

CFLAGS="-std=c89 -ffreestanding -nostdlib -fno-stack-protector -mno-red-zone -Wall -Wextra -I include"

x86_64-elf-gcc $CFLAGS -c src/core/core.c              -o build/core.o
x86_64-elf-gcc $CFLAGS -c src/drivers/drivers.c        -o build/drivers.o
x86_64-elf-gcc $CFLAGS -c src/modules/modules.c        -o build/modules.o
x86_64-elf-gcc $CFLAGS -c src/mm/mm.c                  -o build/mm.o
x86_64-elf-gcc $CFLAGS -c src/mm/heap.c                -o build/heap.o
x86_64-elf-gcc $CFLAGS -c src/mm/pmm.c                 -o build/pmm.o
x86_64-elf-gcc $CFLAGS -c src/sys/pic.c                -o build/pic.o
x86_64-elf-gcc $CFLAGS -c src/sys/pit.c                -o build/pit.o
x86_64-elf-gcc $CFLAGS -c src/sys/sched.c              -o build/sched.o
x86_64-elf-gcc $CFLAGS -c src/sys/syscall.c            -o build/syscall.o
x86_64-elf-gcc $CFLAGS -c src/console/console.c        -o build/console.o
x86_64-elf-gcc $CFLAGS -c src/console/vga.c            -o build/vga.o
x86_64-elf-gcc $CFLAGS -c src/drivers/serial/uart16550.c -o build/uart16550.o
x86_64-elf-gcc $CFLAGS -c src/drivers/keyboards/ps2.c  -o build/ps2.o
x86_64-elf-gcc $CFLAGS -c src/utils/mem.c              -o build/mem.o
x86_64-elf-gcc $CFLAGS -c src/utils/string.c           -o build/string.o
```

---

## 4. Assembling Boot & Architecture Files

### 64-bit (`x86_64`)
```sh
nasm -f elf64 kernel/arch/x86_64/startup.asm -o build/startup.o
nasm -f elf64 asm/x64/util/io64.asm         -o build/io64.o
```

### 32-bit (`x86`)
```sh
nasm -f elf32 asm/x86/util/io.asm -o build/io.o
```

---

## 5. Linking the Kernel

Link your kernel entry point and `mck` object files using `ld/kernel.ld` (or `ld/linker.ld`):

```sh
x86_64-elf-ld -T ld/kernel.ld -z noexecstack -o build/kernel.elf build/*.o
```

The linker script places:
- `.text` (code + multiboot header) at the kernel load address
- `.rodata` (read-only constants)
- `.data` (initialized globals)
- `.bss` (zero-initialized globals, such as static driver/module/task tables)

---

## 6. Creating a Bootable ISO (GRUB)

1. Create the ISO directory structure:
   ```sh
   mkdir -p build/iso/boot/grub
   cp build/kernel.elf build/iso/boot/kernel.elf
   ```
2. Create `build/iso/boot/grub/grub.cfg`:
   ```text
   set timeout=0
   set default=0

   menuentry "mck OS" {
       multiboot2 /boot/kernel.elf
       boot
   }
   ```
3. Generate the ISO:
   ```sh
   grub-mkrescue -o build/mck.iso build/iso
   ```

---

## 7. Running & Debugging in QEMU

### Run Kernel Directly
```sh
qemu-system-x86_64 -kernel build/kernel.elf -serial stdio
```

### Run Bootable ISO
```sh
qemu-system-x86_64 -cdrom build/mck.iso -serial stdio
```

### Debug with GDB
1. Start QEMU paused and listening on TCP port `1234`:
   ```sh
   qemu-system-x86_64 -kernel build/kernel.elf -serial stdio -s -S
   ```
2. Connect GDB in a second terminal:
   ```sh
   gdb build/kernel.elf -ex "target remote localhost:1234" -ex "break kernel_main" -ex "continue"
   ```

### Inspect CPU Exceptions / Triple Faults
```sh
qemu-system-x86_64 -kernel build/kernel.elf -serial stdio -d int,cpu_reset -no-reboot
```
