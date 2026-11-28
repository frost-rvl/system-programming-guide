#pragma once
/* interrupts_enable
 * Sets the CPU interrupt flag (sti). After this call the CPU responds to
 * maskable interrupts
 */
static inline void cpu_interrupts_enable(void) {
  __asm__ volatile("sti" ::: "memory");
}

/* interrupts_disable
 * Clears the CPU interrupt flag (cli). The CPU ignores maskable hardware
 * interrupts
 */
static inline void cpu_interrupts_disable(void) {
  __asm__ volatile("cli" ::: "memory");
}

/* cpu_halt:
 * Stops the CPU until the next interrupt arrives (hlt). Needs interrupts
 * enabled
 */
static inline void cpu_halt(void) { __asm__ volatile("hlt"); }
