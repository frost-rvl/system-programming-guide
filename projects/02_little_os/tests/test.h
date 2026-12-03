#pragma once
#include "include/multiboot.h"
#include "lib/stdbool.h"

/* Testing kernel module program */
bool test_kernel_module(multiboot_info_t *mbinfo);
void test_vga(void);
void test_vga_scroll(void);
void test_serial(void);
void test_stdio(void);
void test_log(void);
void test_string(void);
