#pragma once

#define KBD_DATA_PORT 0x60

/* kbd_init
 * initialize keyboard driver (interrupt handler and irq)
 *
 * */
void kbd_init(void);
