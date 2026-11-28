#pragma once
#include "../arch/x86/idt/idt.h"
#include "../arch/x86/pic/pic.h"
#include "../drivers/keyboard/kbd.h"
#include "../lib/stdint.h"

/* interrupt_handler:
 * Deals with the interrupt signal get by the cpu
 *
 * cpu_state : hold registers state
 * interrupt : the interrupt signal
 * stack_state : hold stack state
 */
void interrupt_handler(struct cpu_state cpu, uint32_t interrupt,
                       struct stack_state stack);
