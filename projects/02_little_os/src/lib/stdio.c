#include "./stdio.h"
#include "../drivers/serial/serial.h"
#include "../drivers/vga/vga.h"
#include "./string.h"

PRIVATE uint8_t current_device = DEVICE_SERIAL;

PRIVATE int dev_write(unsigned char device, char *buf, unsigned int len) {
  switch (device) {
  case DEVICE_SERIAL:
    return serial_write(SERIAL_COM1_BASE, buf, len);
  case DEVICE_VGA:
    return fb_write(buf, len);
  case DEVICE_BOTH: {
    fb_write(buf, len);
    return serial_write(SERIAL_COM1_BASE, buf, len);
  }
  default:
    return EOF;
  }
}

PUBLIC void stdio_set_device(uint8_t device) { current_device = device; }
PUBLIC uint8_t stdio_get_device() { return current_device; }

PUBLIC int putchar(char c) { return dputchar(current_device, c); }
PUBLIC int vprintf(const char *fmt, va_list list) {
  return dvprintf(current_device, fmt, list);
}
PUBLIC int printf(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  int n = dvprintf(current_device, fmt, ap);
  va_end(ap);
  return n;
}
PUBLIC void set_color(unsigned int level) { dset_color(current_device, level); }

PUBLIC int dputchar(unsigned char device, char c) {
  if (dev_write(device, &c, 1) == EOF)
    return EOF;
  return (unsigned char)c;
}

PUBLIC int dvprintf(unsigned char device, const char *fmt, va_list list) {
  int total = 0;
  for (unsigned int i = 0; fmt[i] != '\0'; i++) {
    if (fmt[i] != '%') {
      dputchar(device, fmt[i]);
      total++;
      continue;
    }

    switch (fmt[++i]) {
    case 'c':
      dputchar(device, (char)va_arg(list, int));
      total++;
      break;
    case 's': {
      char *arg = va_arg(list, char *);
      dev_write(device, arg, strlen(arg));
      total += strlen(arg);
      break;
    }
    case 'd': {
      int arg = va_arg(list, int);
      char buffer[100];
      char *arg_str = itoa(arg, buffer, 10);
      dev_write(device, arg_str, strlen(arg_str));
      total += strlen(arg_str);
      break;
    }
    case 'u': {
      unsigned int arg = va_arg(list, unsigned);
      char buffer[100];
      char *arg_str = utoa(arg, buffer, 10);
      dev_write(device, arg_str, strlen(arg_str));
      total += strlen(arg_str);
      break;
    }
    case 'x': {
      int arg = va_arg(list, unsigned int);
      char buffer[100];
      char *arg_str = utoa(arg, buffer, 16);
      dev_write(device, arg_str, strlen(arg_str));
      total += strlen(arg_str);
      break;
    }
    case '%': {
      dputchar(device, '%');
      total++;
      break;
    }
    default: {
      dputchar(device, fmt[i]);
      total++;
      break;
    }
    }
  }
  return total ? total : EOF;
}

PUBLIC int dprintf(unsigned char device, const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  int n = dvprintf(device, fmt, ap);
  va_end(ap);
  return n;
}

PUBLIC void dset_color(unsigned char device, unsigned int level) {
  if (device == DEVICE_BOTH) {
    dset_color(DEVICE_VGA, level);
    dset_color(DEVICE_SERIAL, level);
  }

  switch (level) {
  case COLOR_DEBUG: {
    if (device == DEVICE_VGA)
      fb_set_color(FB_CYAN, FB_BLACK);
    else if (device == DEVICE_SERIAL)
      dev_write(device, "\033[1;36m", 6);
    break;
  }
  case COLOR_INFO: {
    if (device == DEVICE_VGA)
      fb_set_color(FB_GREEN, FB_BLACK);
    else if (device == DEVICE_SERIAL)
      dev_write(device, "\033[1;32m", 6);
    break;
  }
  case COLOR_ERROR: {
    if (device == DEVICE_VGA)
      fb_set_color(FB_RED, FB_BLACK);
    else if (device == DEVICE_SERIAL)
      dev_write(device, "\033[1;31m", 6);
    break;
  }
  case COLOR_RESET: {
    if (device == DEVICE_VGA)
      fb_set_color(FB_WHITE, FB_BLACK);
    else if (device == DEVICE_SERIAL)
      dev_write(device, "\033[1;0m", 6);
    break;
  }
  default:
    break;
  }
}
