#include "idt.h"
#include "arch/x86/gdt/gdt.h"

// https://wiki.osdev.org/Interrupt_Descriptor_Table

/* Create IDT table with many IDT_ENTRIES */
PRIVATE idt_entry_t idt[IDT_ENTRIES];
PRIVATE idt_register_t idtr;

/* Declarations for every stub */
extern void interrupt_handler_0(void);
extern void interrupt_handler_1(void);
extern void interrupt_handler_2(void);
extern void interrupt_handler_3(void);
extern void interrupt_handler_4(void);
extern void interrupt_handler_5(void);
extern void interrupt_handler_6(void);
extern void interrupt_handler_7(void);
extern void interrupt_handler_32(void);
extern void interrupt_handler_33(void);

/* Helper to fill one idt gate */
PRIVATE void idt_set_gate(uint8_t num, uint32_t isr, uint16_t cs,
                          uint8_t flags) {
  idt[num].isr_low = isr & 0xFFFF;
  idt[num].kernel_cs = cs;
  idt[num].reserved = 0;
  idt[num].flags = flags;
  idt[num].isr_high = (isr >> 16) & 0xFFFF;
}

PUBLIC void idt_init(void) {
  idt_set_gate(0, (uint32_t)interrupt_handler_0, KERNEL_CS, 0x8E);
  idt_set_gate(1, (uint32_t)interrupt_handler_1, KERNEL_CS, 0x8E);
  idt_set_gate(2, (uint32_t)interrupt_handler_2, KERNEL_CS, 0x8E);
  idt_set_gate(3, (uint32_t)interrupt_handler_3, KERNEL_CS, 0x8E);
  idt_set_gate(4, (uint32_t)interrupt_handler_4, KERNEL_CS, 0x8E);
  idt_set_gate(5, (uint32_t)interrupt_handler_5, KERNEL_CS, 0x8E);
  idt_set_gate(6, (uint32_t)interrupt_handler_6, KERNEL_CS, 0x8E);
  idt_set_gate(7, (uint32_t)interrupt_handler_7, KERNEL_CS, 0x8E);

  idt_set_gate(32, (uint32_t)interrupt_handler_32, KERNEL_CS, 0x8E);
  idt_set_gate(33, (uint32_t)interrupt_handler_33, KERNEL_CS, 0x8E);

  /*Build the record */
  idtr.limit = sizeof(idt) - 1;
  idtr.base = (uint32_t)&idt;

  idt_load(&idtr);
}
