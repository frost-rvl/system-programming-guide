#ifndef SERIAL_H
#define SERIAL_H

#include "lib/stdint.h"

/* Serial port */

#define SERIAL_COM1_BASE 0x3F8 /* COM1 base port */

/* serial_write
 * Write data into a specific serial port
 *
 * com : The COM port
 * buf : data to write to the serial port
 * len : number of characters to send to serial port
 * return - number of characters written
 * */
int serial_write(uint16_t com, char *buf, uint32_t len);

/* serial_init
 * Configures a COM port with the defaults used by the kernel:
 * 38400 baud (divisor 3 would be 38400; divisor 2 is 57600),
 * 8 data bits, no parity, one stop bit, FIFO enabled, RTS/DTR set.
 *
 * com : The COM port to initialize
 * baud : Baud rate speed
 * 1 = 115200
 * 2 = 57600
 * 3 = 38400
 * 12 = 9600
 * */
int serial_init(uint16_t com, uint32_t baud);

#endif // SERIAL_H
