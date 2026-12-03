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

  // RUN TEST HERE
  if (test_kernel_module(mbinfo) == true) {
    dlog_msg(DEVICE_SERIAL, LOG_DEBUG, "multiboot module loaded successfully!");
  }

  cpu_halt();
  return 35;
}
