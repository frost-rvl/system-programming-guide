#include "../tests/test.h"
#include "arch/x86/cpu/cpu.h"
#include "arch/x86/gdt/gdt.h"
#include "arch/x86/idt/idt.h"
#include "arch/x86/pic/pic.h"
#include "drivers/keyboard/kbd.h"
#include "drivers/serial/serial.h"
#include "drivers/vga/vga.h"
#include "include/multiboot.h"
#include "lib/log.h"
#include "lib/stdio.h"

char *os_name = "little_os";

int kmain(multiboot_info_t *mbinfo) {
  /* console_init */
  stdio_set_device(DEVICE_VGA);
  fb_clear_screen();
  set_color(COLOR_RESET);
  serial_init(SERIAL_COM1_BASE, 57600);
  printf("%s\n", os_name);

  /* Segment setup */
  gdt_init();
  /* Remap interrupt controller then build IDT */
  pic_remap(PIC1_OFFSET, PIC2_OFFSET);
  idt_init();
  /* Init driver */
  kbd_init();

  cpu_interrupts_enable();
  dlog_msg(DEVICE_SERIAL, LOG_INFO, "interrupt enabled\n");

  // Kernel module test
  if (test_kernel_module(mbinfo) == true) {
    dlog_msg(DEVICE_SERIAL, LOG_DEBUG, "multiboot module loaded successfully!");
  }

  cpu_halt();
  // Ever command after this wont work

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
