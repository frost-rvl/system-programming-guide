#include "lib/stdio.h"
#include "test.h"

PUBLIC void test_stdio(void) {
  putchar('A');
  printf("Hello\n");
  int n = printf("%c %s\n", 'B', "DAY");
  printf("%d %x %u\n", n, 0x10, 50000);
  printf("%% %t");
}
