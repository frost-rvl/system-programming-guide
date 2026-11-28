#include "log.h"
#include "stdio.h"

PUBLIC void log_msg(unsigned int type, const char *msg) {
  switch (type) {
  case LOG_DEBUG:
    set_color(COLOR_DEBUG);
    printf("[DEBUG] : ");
    break;
  case LOG_INFO:
    set_color(COLOR_INFO);
    printf("[INFO] : ");
    break;
  case LOG_ERROR:
    set_color(COLOR_ERROR);
    printf("[ERROR] : ");
    break;
  default:
    break;
  }
  printf(msg);
  set_color(COLOR_RESET);
  putchar('\n');
}
