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
#define PIC1_OFFSET 0x20
#define PIC2_OFFSET 0x28
#define PIC2_END_INTERRUPT PIC2_OFFSET + 7

/* PC/AT IRQ line assignments (8259A pin numbers) */
#define IRQ_TIMER 0
#define IRQ_KEYBOARD 1
#define IRQ_CASCADE 2
#define IRQ_COM2 3
#define IRQ_COM1 4
#define IRQ_LPT2 5
#define IRQ_FLOPPY 6
#define IRQ_LPT1 7
#define IRQ_RTC 8
#define IRQ_MOUSE 12
#define IRQ_FPU 13
#define IRQ_ATA_PRIMARY 14
#define IRQ_ATA_SECONDARY 15

/*IRQ to vector*/
#define PIC_IRQ(n) (((n) < 8) ? (PIC1_OFFSET + (n)) : (PIC2_OFFSET + ((n) - 8)))

#define PIC_EOI 0x20

/* NOTE:
 * IRQ : identifies the hardware interrupt line
 * Interrupt vector : identifies the interrupt handler that the CPU should
 * execute
 * PIC1 aka Master : 0-7 IRQs and 0x08-0x0F(8-15) Default vectors
 * PIC2 aka Slave : 8-15 IRQs and 0x70-0x77(112-119) Default vectors
 *
 * NOTE:
 * in x86 CPU reserves 0-32 interrupt vectors for exceptions
 *
 * NOTE:
 * PIC has register called Interrupt Mask Register (IMR)
 * 00000000 (all IRQ are enabled)
 * 00000010 (IRQ1 is enabled)
 * 11111111 (all IRQs are disabled)
 * */

/* reinitialize the PIC controllers, giving them specified vector offsets
 * rather than 8h and 70h, as configured by default
 *
 * ICW1 start initialization and configure basic behavior
 * ICW4 configure CPU operating mode
 * */

#define ICW1_ICW4 0x01     /* Indicates that ICW4 will be present */
#define ICW1_SINGLE 0x02   /* Single (cascade) mode */
#define ICW1_INTERVAL 0x04 /* Call address interval 4 (8) */
#define ICW1_LEVEL 0x08    /* Level triggered (edge) mode */
#define ICW1_INIT 0x10     /* Initialization - required! */

#define ICW4_8086 0x01       /* 8086/88 (MCS-80/85) mode */
#define ICW4_AUTO 0x02       /* Auto (normal) EOI */
#define ICW4_BUF_SLAVE 0x08  /* Buffered mode/slace */
#define ICW4_BUF_MASTER 0x0C /* Buffered mode/master */
#define ICW4_SFNM 0x10       /* Special fully nested (not) */

#define CASCADE_IRQ 2

/* pic_sendEOI
 * Return the 0x20 (End Of interrupt) to the PIC
 *
 * interrupt_vector
 * */
void pic_sendEOI(uint8_t interrupt_vector);

/* pic_remap
 * Adjust the base for IRQs for PICs
 *
 * offset1 : vector offset for master PIC vectors on the master become
 * offset1..offset1+7
 * offset2 : for slave PIC : offset2..offset2+7
 * */
void pic_remap(uint8_t offset1, uint8_t offset2);

/* pic_irq_unmask
 * unmask (enable) the given IRQ
 *
 * irq : interrupt request
 * */
void pic_irq_unmask(uint8_t irq);

/* pic_irq_mask
 * mask (disable) the given IRQ
 *
 * irq : interrupt request
 * */
void pic_irq_mask(uint8_t irq);
