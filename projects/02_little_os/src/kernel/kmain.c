#include "../drivers/serial/serial.h"
#include "../drivers/vga/vga.h"
// #include "../lib/log.h"
#include "../arch/x86/gdt/gdt.h"
#include "../lib/stdio.h"

char *os_name = "little_os";

int kmain() {
  /*GDT init*/
  gdt_init();

  /* Configure COM1 */
  serial_configure_baud_rate(SERIAL_COM1_BASE, 2);
  serial_configure_line(SERIAL_COM1_BASE);
  serial_configure_buffers(SERIAL_COM1_BASE);
  serial_configure_modem(SERIAL_COM1_BASE);

  /* Startup initialization */
  fb_clear_screen();
  printf(DEVICE_VGA, "%s", os_name);

  /* VGA test */
  // char *buf = "----------Hello World!----------\n";
  // fb_write(buf, 33);

  // char *buf2 = "Little_os is actually working...";
  //  fb_write(buf2, 32);
  // char *buf2_bis = "Hello\0Test";
  // fb_write(buf2_bis, 10);

  // char *buf3 = "\nhello worl\b\bd";
  // fb_write(buf3, 14);

  /* Scroll test */
  // char line[9] = "\nLine 00";
  // int i;
  // for (i = 1; i < 30; i++) {
  // line[6] = '0' + (i / 10);
  // line[7] = '0' + (i % 10);
  // fb_write(line, 8);
  //}

  // char *end = "Hello\nGuys";
  // fb_write(end, 10);

  /* Serial Test */
  // char *buf4 = "Hello Other World\n";
  // serial_write(SERIAL_COM1_BASE, buf4, 18);

  /* Stdio Test */
  // putchar(DEVICE_VGA, 'A');
  // printf(DEVICE_VGA, "Hello\n");
  // int n = printf(DEVICE_VGA, "%c %s\n", 'B', "DAY");
  // printf(DEVICE_VGA, "%d %x %u\n", n, 0x10, 50000);
  // printf(DEVICE_VGA, "%% %t");

  /* Log Test */
  // log_msg(DEVICE_VGA, LOG_DEBUG, "test debug");
  // log_msg(DEVICE_VGA, LOG_INFO, "test info");
  // log_msg(DEVICE_VGA, LOG_ERROR, "test error");
  // log_msg(DEVICE_SERIAL, LOG_DEBUG, "test debug");
  // log_msg(DEVICE_SERIAL, LOG_INFO, "test info");
  // log_msg(DEVICE_SERIAL, LOG_ERROR, "test error");

  return 35;
}
