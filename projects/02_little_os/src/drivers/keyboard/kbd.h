#pragma once
#include "../../arch/x86/io/io.h"
#include "../../lib/stdint.h"
#include "../../lib/stdio.h"

#define KBD_DATA_PORT 0x60

/*NOTE:
 * scan-code: is a number used by keyboad protocol to uniquely identify
 * a computer keyboard key.
 * */

/* read_scan_code:
 * Reads a scan code from the keyboad
 *
 * @return the scan code (NOT and ASCII character)
 * */

uint8_t kbd_read_scan_code(void);

/* kbd_handle
 * Translate scancode into ascii code and print
 *
 * scancode: the scancode to be printed
 * */
void kbd_handle(uint8_t scancode);
