#ifndef INCLUDE_IO_H
#define INCLUDE_IO_H
#include "../../../lib/stdint.h"

/* outb:
 * Sends the given data to the given I/O port. Defined in io.s
 *
 * port : The I/O port to send the data
 * data : The data to send to the I/O port
 * */

void outb(uint16_t port, uint8_t data);

/* inb:
 * Read a byte from an I/O port
 *
 * port : the address of the I/O port
 * return - The read type
 * */

uint8_t inb(uint16_t port);

/* io_wait
 * Wait a very small amount of time on unused port
 * like 0x80 for Linux
 * */
void io_wait(void);

#endif // INCLUDE_IO_H
