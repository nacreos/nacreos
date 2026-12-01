#include "idt.h"
#include "config.h"
#include "io/io.h"
#include "memory/memory.h"
#include "terminal/terminal.h"
#include <stdint.h>

extern void idt_load(struct idtr_desc *ptr);
extern void int21h();
extern void no_interrupt();

void int21h_handler() {
  terminal_println("Keyboard pressed!", 15);
  outb(0x20, 0x20);
}

void no_interrupt_handler() { outb(0x20, 0x20); }
struct idt_desc idt_descriptors[NACREOS_TOTAL_INTERRUPTS];
struct idtr_desc idtr_descriptor;

void idt_zero() { terminal_error_message("Divide by zero"); }

void idt_set(int interrupt_no, void *address) {
  struct idt_desc *desc = &idt_descriptors[interrupt_no];
  desc->offset_1 = (uint32_t)address & 0x0000ffff;
  desc->selector = KERNEL_CODE_SELECTOR;
  desc->zero = 0x00;
  desc->type_attr = 0xee; // 0b110110
  desc->offset_2 = (uint32_t)address >> 16;
}

void idt_init() {
  memset(idt_descriptors, 0, sizeof(idt_descriptors));
  idtr_descriptor.limit = sizeof(idt_descriptors) - 1;
  idtr_descriptor.base = (uint32_t)idt_descriptors;

  for (int i = 0; i < NACREOS_TOTAL_INTERRUPTS; i++)
    idt_set(i, no_interrupt);

  idt_set(0, idt_zero);
  idt_set(0x21, int21h);

  // call to asm to load idt
  idt_load(&idtr_descriptor);
}
