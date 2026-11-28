#pragma once
#include "idt.h"
#include "lib/stdint.h"

/* isr_handler_t
 *
 * Handle one interrupt vector
 * */
typedef void (*isr_handler_t)(struct cpu_state *, struct stack_state *);

/* isr_register
 * Attaches a handler to an interrupt vector
 *
 * */
void isr_register(uint8_t vector, isr_handler_t handler);

/* interrupt_handler:
 * Deals with the interrupt signal get by the cpu
 *
 * cpu_state : hold registers state
 * interrupt : the interrupt signal
 * stack_state : hold stack state
 */
void interrupt_handler(struct cpu_state cpu, uint32_t interrupt,
                       struct stack_state stack);
