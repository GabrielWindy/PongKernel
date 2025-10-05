#include "stdbool.h"
#include "stddef.h"
#include "stdint.h"

#include "vga_driver.h"

void kmain(uint32_t magic, uint32_t addr) {

  if (magic != 0x36d76289) {
    return;
  }

  vga_initialize();
  vga_print("Kernel initialized :)!\n");
  vga_set_color(VGA_COLOR_WHITE, VGA_COLOR_GREEN);
  vga_print("NO ERRORS :D");
}