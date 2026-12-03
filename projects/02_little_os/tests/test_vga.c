#include "drivers/vga/vga.h"
#include "test.h"

PUBLIC void test_vga(void) {
  char *buf = "----------Hello World!----------\n";
  fb_write(buf, 33);

  char *buf2 = "Little_os is actually working...";
  fb_write(buf2, 32);
  char *buf2_bis = "Hello\0Test";
  fb_write(buf2_bis, 10);

  char *buf3 = "\nhello worl\b\bd";
  fb_write(buf3, 14);
}

PUBLIC void test_vga_scroll() {
  char line[9] = "\nLine 00";
  int i;
  for (i = 1; i < 30; i++) {
    line[6] = '0' + (i / 10);
    line[7] = '0' + (i % 10);
    fb_write(line, 8);
  }
  char *end = "Hello\nGuys";
  fb_write(end, 10);
}
