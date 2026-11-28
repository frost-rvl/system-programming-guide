#include "./kbd.h"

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

PUBLIC uint8_t kbd_read_scan_code(void) { return inb(KBD_DATA_PORT); }

PUBLIC void kbd_handle(uint8_t scancode) {
  char c = scancode_to_ascii(scancode);
  if (c) {
    putchar(DEVICE_SERIAL, c);
    putchar(DEVICE_VGA, c);
  }
}
