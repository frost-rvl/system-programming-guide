#include "kbd.h"
#include "arch/x86/idt/idt.h"
#include "arch/x86/idt/isr.h"
#include "arch/x86/io/io.h"
#include "arch/x86/pic/pic.h"
#include "lib/stdio.h"

// Translate scancode from keyboard into ascii
// https://wiki.osdev.org/index.php?title=PS/2_Keyboard
// https://www.youtube.com/watch?v=dtuPghvrXUo
PRIVATE char scancode_to_ascii(uint8_t sc) {
  // scan code set 1
  static const uint8_t ascii[] = {
      // static to make it live inside .rodata
      0, // nothing
      0, // escape pressed
      '1',  '2', '3', '4', '5', '6', '7', '8', '9', '0', '-',  '=', //
      0, // backspace pressed
      0, // tab pressed
      'q',  'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[',  ']', //
      0, // enter pressed
      0, // left control pressed
      'a',  's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', //
      '`',
      0, // left shift pressed
      '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', //
      0, // right shift pressed
      '*',
      0,   // left alt pressed
      ' ', // space pressed
  };

  if (sc & 0x80)
    return 0;

  if (sc >= sizeof(ascii))
    return 0;

  return ascii[sc];
}

/*NOTE:
 * scan-code: is a number used by keyboad protocol to uniquely identify
 * a computer keyboard key.
 * */

/* read_scan_code:
 * Reads a scan code from the keyboad
 *
 * @return the scan code (NOT and ASCII character)
 * */
PRIVATE uint8_t kbd_read_scan_code(void) { return inb(KBD_DATA_PORT); }

/* kbd_handler
 * Translate scancode into ascii code and print
 *
 * cpu : cpu state before interrupt
 * stack : stack state before interrupt
 * */
PRIVATE void kbd_handler(struct cpu_state *cpu, struct stack_state *stack) {
  // unused
  (void)cpu;
  (void)stack;
  char c = scancode_to_ascii(kbd_read_scan_code());
  if (c) {
    putchar(c);
  }
}

PUBLIC void kbd_init(void) {
  isr_register(PIC_IRQ(IRQ_KEYBOARD), kbd_handler);
  pic_irq_unmask(IRQ_KEYBOARD);
}
