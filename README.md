<div align="center">

<img src="assets/OS.png" alt="ZeroOS Banner" width="100%" />

**A minimal, freestanding 32-bit x86 operating system kernel engineered from bare metal.**

<p>
  <img src="https://img.shields.io/badge/ARCH-x86__32_(i386)-000000?style=for-the-badge&logo=intel&logoColor=white" alt="x86_32" />
  <img src="https://img.shields.io/badge/LANG-C_%2B_NASM-111111?style=for-the-badge&logo=c&logoColor=white" alt="C and NASM" />
  <img src="https://img.shields.io/badge/BOOT-GRUB2_Multiboot1-1A1A1A?style=for-the-badge&logo=gnu&logoColor=white" alt="GRUB2 Multiboot1" />
  <img src="https://img.shields.io/badge/EMULATOR-QEMU-222222?style=for-the-badge&logo=qemu&logoColor=white" alt="QEMU" />
  <img src="https://img.shields.io/badge/KERNEL_CODE-100%25_HANDWRITTEN-000000?style=for-the-badge" alt="100% Handwritten" />
</p>

[Architecture](#architecture) &bull;
[Hardware Map](#hardware--register-map) &bull;
[Project Layout](#project-layout) &bull;
[Build & Boot](#build--boot) &bull;
[Roadmap](#kernel-roadmap)

</div>

---

> [!IMPORTANT]
> **Zero-Abstraction Philosophy:** Every instruction, linker section, port I/O wrapper, and hardware driver in ZeroOS is written **100% by hand from scratch** in NASM Assembly and freestanding C—no standard library, no runtime bloat, and no AI-generated kernel code. Built alongside [*The Little Book About OS Development*](https://littleosbook.github.io/).

---

## Architecture

GitHub renders the execution pipeline below interactively—zoom and pan to trace the handoff from firmware to C kernel space.

```mermaid
flowchart LR
    BIOS["QEMU / x86 BIOS"] --> GRUB["GRUB2\n(Multiboot1 Header\n0x1BADB002)"]
    GRUB --> LOADER["loader.s\n(4 KB .bss Stack\nesp = stack + 4096)"]
    LOADER --> KMAIN["src/kmain.c\nint kmain(void)"]
    KMAIN --> FB["src/fb.c\nVGA Text Mode\nMMIO 0x000B8000"]
    KMAIN --> SER["src/serial.c\nCOM1 UART\nPort 0x3F8"]
    FB --> IO["src/io.s\noutb / inb"]
    SER --> IO
    IO --> HW["x86 Hardware I/O Bus"]
```

---

## Hardware & Register Map

Click any panel below to inspect the low-level memory addresses, port mappings, and toolchain internals powering ZeroOS.

<details>
<summary><strong>VGA Text-Mode Driver & Hardware Cursor (<code>src/fb.c</code>)</strong></summary>
<br />

| Resource | Address / Port | Details |
| :--- | :--- | :--- |
| **Framebuffer MMIO** | `0x000B8000` | 80&times;25 text grid; 16 bits per cell (8-bit ASCII + 4-bit FG + 4-bit BG) |
| **VGA Command Port** | `0x3D4` | Selects internal CRT controller register (`14` = high cursor byte, `15` = low cursor byte) |
| **VGA Data Port** | `0x3D5` | Writes the 8-bit payload for the selected cursor register |
| **Verified Baseline** | Cell `0` | Green `'A'` on dark grey rendered cleanly in QEMU via `fb_write_cell` |

</details>

<details>
<summary><strong>COM1 Serial UART Driver (<code>src/serial.c</code>)</strong></summary>
<br />

| Register Offset | Port (`COM1`) | Configuration Value | Purpose |
| :--- | :--- | :--- | :--- |
| **Line Control (DLAB)** | `0x3F8 + 3` | `0x80` | Enables Divisor Latch Access Bit to program baud rate divisor |
| **Line Format** | `0x3F8 + 3` | `0x03` | Configures **8N1** (8 data bits, no parity, 1 stop bit) |
| **FIFO Control** | `0x3F8 + 2` | `0xC7` | Enables FIFO, clears RX/TX queues, sets 14-byte trigger threshold |
| **Modem Control** | `0x3F8 + 4` | `0x03` | Asserts RTS &amp; DTR (ready to transmit/receive) |
| **Line Status (Poll)** | `0x3F8 + 5` | `inb(com + 5) & 0x20` | Polls bit 5 until transmit holding register is empty before writing |

</details>

<details>
<summary><strong>Freestanding Toolchain & Compiler Flags Breakdown</strong></summary>
<br />

ZeroOS compiles with strict warning discipline (`-Wall -Wextra -Werror`) and zero host libc leakage:

| Tool | Flags | Why It Matters |
| :--- | :--- | :--- |
| **`gcc`** | `-m32` | Targets 32-bit x86 protected mode |
| **`gcc`** | `-nostdlib -nostdinc -nostartfiles -nodefaultlibs` | Strips host standard library, headers, and CRT startup stubs |
| **`gcc`** | `-fno-builtin -fno-stack-protector` | Disables compiler-injected runtime symbols (`memcpy`, stack canaries) |
| **`gcc`** | `-Wall -Wextra -Werror -c` | Enforces zero-warning compilation into relocatable object files |
| **`nasm`** | `-f elf` | Assembles 32-bit ELF object files (`loader.s`, `src/io.s`) |
| **`ld`** | `-T linker.ld -melf_i386` | Places `.multiboot`, `.text`, `.rodata`, `.data`, `.bss` at exact entry `loader` |
| **`grub-mkrescue`** | `-o ZeroOS.iso isodir` | Packages `kernel.elf` into a bootable GRUB2 ISO image |

</details>

<details>
<summary><strong>Bootloader Configuration &amp; Clean Policy</strong></summary>
<br />

`isodir/boot/grub/grub.cfg` boots `kernel.elf` immediately with zero menu delay:

```text
set timeout=0
set default=0

menuentry "ZeroOS" {
    multiboot /boot/kernel.elf
    boot
}
```

Running `make clean` strips `*.o`, `src/*.o`, `kernel.elf`, `ZeroOS.iso`, and `isodir/boot/kernel.elf` while **preserving** `isodir/boot/grub/grub.cfg`.

</details>

---

## Project Layout

```text
ZeroOS/
├── include/
│   ├── fb.h                  # VGA framebuffer & cursor driver declarations
│   ├── io.h                  # x86 I/O port wrapper declarations
│   └── serial.h              # COM1 serial driver declarations
├── isodir/
│   └── boot/grub/grub.cfg    # GRUB2 Multiboot1 boot entry
├── references/               # Local OS dev documentation & book PDF
├── src/
│   ├── fb.c                  # VGA MMIO framebuffer & hardware cursor driver
│   ├── io.s                  # x86 I/O port assembly wrappers (outb, inb)
│   ├── kmain.c               # C kernel entry point — int kmain(void)
│   └── serial.c              # COM1 (0x3F8) UART driver for kernel debug logging
├── .gitignore
├── linker.ld                 # Custom i386 ELF memory layout (entry: loader)
├── loader.s                  # Multiboot1 header, 4 KB aligned .bss stack, kmain jump
├── Makefile                  # Build, GRUB2 ISO packaging, QEMU run, and clean targets
└── README.md
```

---

## Build & Boot

### 1. Prerequisites (Ubuntu / Debian)

```bash
sudo apt update && sudo apt install -y \
  build-essential gcc-multilib nasm grub-pc-bin xorriso mtools qemu-system-x86
```

### 2. Clone & Build

```bash
git clone [https://github.com/jayeshv18/ZeroOS.git](https://github.com/jayeshv18/ZeroOS.git)
cd ZeroOS
make
```

### 3. Boot in QEMU

```bash
# Standard boot
qemu-system-i386 -cdrom ZeroOS.iso

# Boot with live COM1 serial logs routed to your terminal
qemu-system-i386 -cdrom ZeroOS.iso -serial stdio
```

### 4. Clean Build Artifacts

```bash
make clean
```

---

## Kernel Roadmap

Tracking progress chapter-by-chapter through bare-metal x86Bring-up:

### Phase 1 — Boot & Core Runtime
- [x] Multiboot 1 assembly bootloader (`loader.s`) &amp; custom ELF linker script (`linker.ld`)
- [x] GRUB2 ISO build pipeline (`grub-mkrescue`) &amp; QEMU i386 boot verification
- [x] 4 KB 4-byte aligned kernel stack in `.bss` &amp; handoff to C (`kmain`)

### Phase 2 — Hardware I/O & Output Drivers
- [x] Low-level x86 port I/O wrappers (`outb` / `inb`) in NASM
- [x] VGA text-mode framebuffer cell writer (`0x000B8000`) &amp; cursor control (`0x3D4` / `0x3D5`)
- [x] Modular COM1 (`0x3F8`) serial port driver (`serial_init`, `serial_write`)
- [ ] Wire live COM1 serial logging into `kmain.c` &amp; `Makefile` (`-serial stdio`)
- [ ] Buffered string output (`fb_write`), newline handling, and terminal scrolling

### Phase 3 — CPU Protection & Interrupts
- [ ] Global Descriptor Table (GDT) &amp; segment register reload (`lgdt` + far jump)
- [ ] Interrupt Descriptor Table (IDT) &amp; CPU exception handlers
- [ ] 8259 PIC remapping &amp; PS/2 keyboard scan-code driver (`0x60`)

### Phase 4 — Memory Management & User Space
- [ ] Physical frame allocator &amp; x86 paging
- [ ] Kernel heap allocator (`kmalloc` / `kfree`)
- [ ] Ring 3 user-mode transition &amp; syscall interface

---

## Workflow & Conventions

This repository follows **Conventional Commits** to keep kernel history clean and auditable:

| Prefix | Usage |
| :--- | :--- |
| `feat:` | New kernel subsystems, drivers, or hardware interfaces |
| `fix:` | Assembly, ABI, register, or memory bug fixes |
| `build:` | `Makefile`, linker script, or GRUB2 ISO pipeline updates |
| `docs:` | Architecture notes, hardware references, and `README.md` |

---

<div align="center">

Built from scratch by **[@jayeshv18](https://github.com/jayeshv18)** &mdash; *down to the last byte.*

</div>
