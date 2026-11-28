#include "pic.h"
#include "arch/x86/io/io.h"

// https://wiki.osdev.org/8259_PIC

PUBLIC void pic_sendEOI(uint8_t interrupt_vector) {
  if (interrupt_vector < PIC1_OFFSET || interrupt_vector > PIC2_END_INTERRUPT) {
    return;
  }

  // issue the command for both PIC in case of PIC2
  if (interrupt_vector >= PIC2_OFFSET) {
    outb(PIC2_COMMAND, PIC_EOI);
  }

  outb(PIC1_COMMAND, PIC_EOI);
}

PUBLIC void pic_remap(uint8_t offset1, uint8_t offset2) {

  // ICW1: Tell the PIC to initialize
  outb(PIC1_COMMAND,
       ICW1_INIT | ICW1_ICW4); // Start initialization in cascade mode
  io_wait();
  outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4);
  io_wait();

  // ICW2: PIC now expects the vector offset
  outb(PIC1_DATA, offset1);
  io_wait();
  outb(PIC2_DATA, offset2);
  io_wait();

  // ICW3: PIC now expects cascade configuration
  outb(PIC1_DATA, 1 << CASCADE_IRQ);
  // tell Master PIC that there is a slave PIC at IRQ2
  io_wait();
  outb(PIC2_DATA, CASCADE_IRQ);
  // tell Slave PIC its cascade identity
  io_wait();

  // ICW4: PIC now expects CPU mode
  outb(PIC1_DATA, ICW4_8086);
  io_wait();
  outb(PIC2_DATA, ICW4_8086);
  io_wait();

  // Mask both PICs by default
  outb(PIC1_DATA, 0xFF);
  outb(PIC2_DATA, 0xFF);
}

PUBLIC void pic_irq_unmask(uint8_t irq) {
  uint16_t port;
  uint8_t value;

  if (irq < 8) {
    port = PIC1_DATA;
  } else {
    port = PIC2_DATA;
    irq -= 8;
  }

  // read and modify current IMR
  value = inb(port) & ~(1 << irq);
  outb(port, value);
}

PUBLIC void pic_irq_mask(uint8_t irq) {
  uint16_t port;
  uint8_t value;

  if (irq < 8) {
    port = PIC1_DATA;
  } else {
    port = PIC1_DATA;
    irq -= 8;
  }

  value = inb(port) | (1 << irq);
  outb(port, value);
}
