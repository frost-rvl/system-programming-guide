#include "drivers/serial/serial.h"
#include "test.h"

PUBLIC void test_serial(void) {
  char *buf4 = "Hello Other World\n";
  serial_write(SERIAL_COM1_BASE, buf4, 18);
}
