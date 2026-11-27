#pragma once
#include "../../../kernel/interrupt.h"
#include "../../../lib/stdint.h"

#define IDT_ENTRIES 256
#define KERNEL_CS 0x08

/* Interrupt Entry */
typedef struct {
  uint16_t isr_low;   // lower 16 bits of the ISR's address
  uint16_t kernel_cs; // the offset of GDT for segment selector
  uint8_t reserved;   // set to zero
  uint8_t flags;      // P + DLP + D
  uint16_t isr_high;  // higher 16 bits of the ISR's address
} __attribute__((packed)) idt_entry_t;

/* IDT Record structure */
typedef struct {
  uint16_t limit;
  uint32_t base;
} __attribute__((packed)) idt_record_t;

/* Saves registers state */
struct cpu_state {
  uint32_t eax;
  uint32_t ebx;
  uint32_t ecx;
  uint32_t edx;
  uint32_t esi;
  uint32_t edi;
  uint32_t ebp;
} __attribute__((packed));

/* Interrupt information pushed into the stack */
struct stack_state {
  uint32_t error_code;
  uint32_t eip;
  uint32_t cs;
  uint32_t eflags;
} __attribute__((packed));

/*  load_idt:
 *  Load the IDT into memory (declared inside idt.s)
 *
 *  idtr: record to specify the table base address and the size
 */
void idt_load(idt_record_t *idtr);

/* init_idt:
 *
 * Initialize the IDT
 * */
void idt_init(void);
