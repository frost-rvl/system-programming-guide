#include "./interrupt.h"
// #include "../drivers/serial/serial.h"

PUBLIC void interrupt_handler(struct cpu_state cpu, uint32_t interrupt,
                              struct stack_state stack) {
  // unused for now
  (void)cpu;
  (void)stack;

  if (interrupt < PIC1_OFFSET) {
    for (;;)
      __asm__ volatile("hlt");
  }

  if (interrupt == PIC_IRQ(IRQ_TIMER)) {
    // DEBUG: serial_write(SERIAL_COM1_BASE, "tick\n", 5);
  }
  if (interrupt == PIC_IRQ(IRQ_KEYBOARD)) {
    // DEBUG: serial_write(SERIAL_COM1_BASE, "kbd\n", 4);
    uint8_t sc = kbd_read_scan_code();
    dprintf(DEVICE_SERIAL, "sc=%x\n", sc);
    kbd_handle(sc);
  }

  pic_sendEOI(interrupt);
}
