#include "isr.h"
#include "arch/x86/pic/pic.h"

PRIVATE isr_handler_t handlers[IDT_ENTRIES];

PUBLIC void isr_register(uint8_t vector, isr_handler_t handler) {
  handlers[vector] = handler;
}

PUBLIC void interrupt_handler(struct cpu_state cpu, uint32_t interrupt,
                              struct stack_state stack) {

  if (handlers[interrupt])
    handlers[interrupt](&cpu, &stack);

  pic_sendEOI(interrupt);
}
