#include "log.h"
#include "stdio.h"

PUBLIC void log_msg(unsigned int type, const char *msg) {
  dlog_msg(stdio_get_device(), type, msg);
}

PUBLIC void dlog_msg(uint8_t device, unsigned int type, const char *msg) {
  switch (type) {
  case LOG_DEBUG:
    dset_color(device, COLOR_DEBUG);
    dprintf(device, "[DEBUG] : ");
    break;
  case LOG_INFO:
    dset_color(device, COLOR_INFO);
    dprintf(device, "[INFO] : ");
    break;
  case LOG_ERROR:
    dset_color(device, COLOR_ERROR);
    dprintf(device, "[ERROR] : ");
    break;
  default:
    break;
  }
  dprintf(device, msg);
  dset_color(device, COLOR_RESET);
  dputchar(device, '\n');
}
