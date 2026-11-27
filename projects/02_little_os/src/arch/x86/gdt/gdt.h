#pragma once
#include "../../../lib/stdint.h"

#define GDT_ENTRIES 5

/* Raw indices into gdt_entries[] */
#define GDT_NULL 0
#define GDT_KERNEL_CODE 1
#define GDT_KERNEL_DATA 2
#define GDT_USER_CODE 3
#define GDT_USER_DATA 4

/* Selectors
 * selector = index (13bits) | TI (1bit) | RPL(2bit)
 * that's why we shidt << 3
 * RPL(request privilege level) = 11 or 3 for user mode
 * */
// ring 0
#define KERNEL_CS ((GDT_KERNEL_CODE << 3) | 0) // 0x08
#define KERNEL_DS ((GDT_KERNEL_DATA << 3) | 0) // 0x10
// ring 3
#define USER_CS ((GDT_USER_CODE << 3) | 3) // 0x1B
#define USER_DS ((GDT_USER_DATA << 3) | 3) // 0x23

// try to mess around by reorder this struct
typedef struct {
  uint16_t limit_low;
  uint16_t base_low;
  uint8_t base_middle;
  uint8_t access_byte;
  uint8_t granularity; // flags | limit_middle
  uint8_t base_high;

} __attribute__((packed)) gdt_entry_t;

// gdt register
typedef struct {
  uint16_t size;
  uint64_t base;
} __attribute__((packed)) gdt_register_t;

/* init_gdt
 * Initialize the GDT table
 *
 * */
void gdt_init();
