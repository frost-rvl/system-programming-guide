#ifndef STDIO_H
#define STDIO_H

#include "./stdarg.h"
#include "./stdint.h"

/* Device type used */
#define DEVICE_VGA 0
#define DEVICE_SERIAL 1
#define DEVICE_BOTH 2

/* DIFFERENT COLOR LEVEL */
enum { COLOR_DEBUG, COLOR_INFO, COLOR_ERROR, COLOR_RESET };

/* The value returned by putchar and similar functions to indicate the
   end of the file.  */
#define EOF (-1)

/* stdio_set_device
 *
 * device : the device to use
 * */
void stdio_set_device(uint8_t device);

/* stdio_get_device
 *
 * return uint8_t the device type
 * */
uint8_t stdio_get_device();

/* printf
 * Write the formatted string into specific device
 *
 * device : enum to define which device to send
 * fmt : the formatted text
 * ... : indicate that the function take variable argument list
 * */
int printf(const char *fmt, ...);

/* vprintf
 * Sends formatted output to device using an argument list passed to it
 *
 * device : enum to define which device to send
 * fmt : the formatted text
 * va_list : variable argument list
 * */
int vprintf(const char *fmt, va_list list);

/* putchar
 * Write one character into device
 *
 * device : enum to define which device to send
 * c : the character to print
 * */
int putchar(char c);

/* set_color
 * Change the color of the output device
 *
 * device : the target device
 * level : the color level
 * */
void set_color(unsigned int level);

/* explicit device versions for the same functions above
 * */
int dprintf(uint8_t device, const char *fmt, ...);
int dvprintf(uint8_t device, const char *fmt, va_list list);
int dputchar(uint8_t device, char c);
void dset_color(uint8_t device, unsigned int level);

#endif // STDIO_H
