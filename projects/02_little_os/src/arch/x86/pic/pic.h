#pragma once
#include "../../../lib/stdint.h"
#include "../io/io.h"

/*IO base address for master PIC*/
#define PIC1 0x20
#define PIC1_COMMAND PIC1
#define PIC1_DATA (PIC1 + 1)

/*IO base address for slave PIC*/
#define PIC2 0xA0
#define PIC2_COMMAND PIC2
#define PIC2_DATA (PIC2 + 2)

/* The PIC interrupts have been remapped */
#define PIC1_START_INTERRUPT 0x20
#define PIC2_START_INTERRUPT 0x28
#define PIC2_END_INTERRUPT PIC2_START_INTERRUPT + 7

#define PIC_ACK 0x20

/* pic_acknowledge
 * Acknowledge an interrupt from either PIC1 or PIC2
 *
 * */
void pic_acknowledge(uint32_t interrupt);

/* pic_remap
 * Adjust the base for IRQs out of the intel CPU range
 *
 * */
void pic_remap(void);

/* pic_unmask
 * Clear IMR (interrupt Mask Register) bit in PIC
 *
 * */
void pic_unmask(uint8_t irq);
