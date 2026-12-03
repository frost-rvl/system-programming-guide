#include "lib/log.h"
#include "lib/stdio.h"
#include "test.h"

PUBLIC void test_log(void) {
  dlog_msg(DEVICE_VGA, LOG_DEBUG, "test debug");
  dlog_msg(DEVICE_VGA, LOG_INFO, "test info");
  dlog_msg(DEVICE_VGA, LOG_ERROR, "test error");
  dlog_msg(DEVICE_SERIAL, LOG_DEBUG, "test debug");
  dlog_msg(DEVICE_SERIAL, LOG_INFO, "test info");
  dlog_msg(DEVICE_SERIAL, LOG_ERROR, "test error");
}
