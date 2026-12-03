#include "lib/log.h"
#include "lib/stdbool.h"
#include "lib/stdint.h"
#include "lib/stdio.h"
#include "test.h"

PUBLIC bool test_kernel_module(multiboot_info_t *mbinfo) {
  if (mbinfo->mods_count == 0) {
    dlog_msg(DEVICE_SERIAL, LOG_ERROR, "No multiboot modules found\n");
    return false;
  }
  module_t *modules = (module_t *)mbinfo->mods_addr;
  uint32_t address_of_module = modules->mod_start;
  typedef void (*call_module_t)(void);
  call_module_t start_program = (call_module_t)address_of_module;
  start_program();
  return true;
}
