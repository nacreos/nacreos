<h1 align="center">
nacreOs
</h1>
<p align="center">
A small x86 hobby operating system built from the ground up.
nacreOS currently boots through BIOS into 32-bit protected mode and brings up a C kernel with VGA text output,
interrupt handling, a kernel heap, and paging. Future plans include a filesystem and userspace shell programs.
</p>

## Progress

- [x] BIOS boot sector enters 32-bit protected mode and loads the kernel from disk.
- [x] Assembly entry sets up the stack and calls the C kernel.
- [x] VGA text output supports strings, newlines, and color attributes.
- [x] IDT is initialized and loaded, with assembly stubs for IRQ handling.
- [x] x86 port-I/O helpers and a freestanding `memset` are available to the kernel.
- [x] Master PIC setup enables interrupts; the keyboard IRQ handler prints a diagnostic.
- [x] Basic ATA PIO disk reads are exposed through a disk abstraction for the primary master drive.
- [x] Basic heap implementation using one byte per entry. Each entry stores its state, if it is first and if it has following blocks.
- [x] Paging setup builds an identity map of the 4 GiB address space with 4 KiB pages, loads the page directory into CR3, and enables paging in CR0.

## Build and run

Requires the `i686-elf` toolchain in `../cross/bin`, NASM, and QEMU.

```sh
./build.sh cb   # clean, then build
./build.sh cbr  # clean, build, then run
```
