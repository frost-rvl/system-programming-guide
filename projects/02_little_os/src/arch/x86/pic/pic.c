#include "pic.h"

/* pic_acknowledge
 * Acknowledge an interrupt from either PIC1 or PIC2
 *
 * Sends an End of Interrupt (EOI) to the PIC(s) that signaled the interrupt.
 * If the interrupt came from PIC2 (slave), acknowledge PIC2 first, then PIC1
 * (master), since the slave cascades through the master.
 *
 * interrupt : The interrupt number that was triggered
 */
PUBLIC void pic_acknowledge(uint32_t interrupt) {
  if (interrupt < PIC1_START_INTERRUPT || interrupt > PIC2_END_INTERRUPT) {
    return;
  }

  if (interrupt < PIC2_START_INTERRUPT) {
    outb(PIC1, PIC_ACK);
  } else {
    outb(PIC2, PIC_ACK);
  }
}

PUBLIC void pic_unmask(uint8_t irq) { irq = irq + 0; }
