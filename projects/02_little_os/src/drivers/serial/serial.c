#include "serial.h"
#include "arch/x86/io/io.h"

/* The I/O ports */

/* All the I/O ports are calculated relative to the data port. This is because
 * all serial ports (COM1, COM2, COM3, COM4) have their ports int the same
 * order, but they start at different values
 * */

#define SERIAL_DATA_PORT(base) (base)
#define SERIAL_FIFO_COMMAND_PORT(base) (base + 2)
#define SERIAL_LINE_COMMAND_PORT(base) (base + 3)
#define SERIAL_MODEM_COMMAND_PORT(base) (base + 4)
#define SERIAL_LINE_STATUS_PORT(base) (base + 5)

#define SERIAL_BASE_BAUD 115200

/* The I/O port commands */

/* SERIAL_LINE_ENABLE_DLAB:
 * Tells the serial port to expect first the highest 8 bits on the data port,
 * then the lowest 8 bits will follow
 * */

#define SERIAL_LINE_ENABLE_DLAB 0x80

/* serial_is_transmit_fifo_empty
 * Checks whether the transmit FIFO queue  is empty or not for the given COM
 * port.
 *
 * com : The COM port
 * return - 0 if the transmit FIFO queue is not empty ( the port is not ready )
 *          1 if the transmit FIFO queue is empty ( the port is ready )
 * */

PRIVATE int serial_is_transmit_fifo_empty(uint16_t com) {
  /* 0x20 = 0010 0000 a filter to the corresponding bit on the status */
  return inb(SERIAL_LINE_STATUS_PORT(com)) & 0x20;
}

/* serial_configure_baud_rate
 * Sets the speed of the data being sent. The default speed of a serial port is
 * 115200 bits/s. The argument is a divisor of that number, hence the resulting
 * speed becomes (115200 / divisor) bits/s
 *
 * com : The COM port to configure
 * divisor : The divisor
 * */
PRIVATE void serial_configure_baud_rate(uint16_t com, uint16_t divisor) {
  outb(SERIAL_LINE_COMMAND_PORT(com), SERIAL_LINE_ENABLE_DLAB);
  outb(SERIAL_DATA_PORT(com), divisor & 0x00FF);
  outb(SERIAL_DATA_PORT(com) + 1, (divisor >> 8) & 0x00FF);
}

/* serial_configure_line
 * Configures the line of the given serial port. The port is set to have a
 * data length of 8 bits, no parity bits, one stop bit and break control
 * disabled
 *
 * com : The COM port to configure
 * */
PRIVATE void serial_configure_line(uint16_t com) {
  outb(SERIAL_LINE_COMMAND_PORT(com), 0x03);
  // Enable Data bits
}

/* serial_configure_buffers
 * Configures the buffer of the given serial port. The port is set to have a
 * FIFO enabled, to clear both receiver and transmission FIFI queues and
 * use 14 bytes as size of queue
 *
 * com : The COM port to configure
 * */
PRIVATE void serial_configure_buffers(uint16_t com) {
  outb(SERIAL_FIFO_COMMAND_PORT(com), 0xC7);
}

/* serial_configure_modem
 * Control the flow via RTS (Ready To Transmit) and DTR (Data Terminal Ready)
 * that we set both to 1. We don't enable interupts because we won't handle any
 * received data.
 *
 * com : The COM port to configure
 * */
PRIVATE void serial_configure_modem(uint16_t com) {
  outb(SERIAL_MODEM_COMMAND_PORT(com), 0x03);
  // Enable DTR and RTS
}

PUBLIC int serial_write(uint16_t com, char *buf, uint32_t len) {
  unsigned int i;
  for (i = 0; i < len; i++) {
    while (serial_is_transmit_fifo_empty(com) == 0)
      ;
    outb(SERIAL_DATA_PORT(com), buf[i]);
  }
  return i;
}

PUBLIC int serial_init(uint16_t com, uint32_t baud) {
  if (baud == 0 || baud > SERIAL_BASE_BAUD)
    return -1;
  serial_configure_baud_rate(com, SERIAL_BASE_BAUD / baud);
  serial_configure_line(com);
  serial_configure_buffers(com);
  serial_configure_modem(com);
  return 0;
}
