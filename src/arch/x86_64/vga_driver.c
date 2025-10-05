#include "vga_driver.h"

void vga_initialize(void) {
    vga_current_color = vga_entry_color(VGA_COLOR_LIGHT_GRAY, VGA_COLOR_BLACK);
    vga_current_row = 0;
    vga_current_column = 0;
    // Clear screen
    uint16_t blank = vga_entry(' ', vga_current_color);
    for (size_t i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga_buffer[i] = blank;
    }
}

// Print a null-terminated string
void vga_print(const char* str) {
    for (size_t i = 0; str[i] != '\0'; i++) {
        vga_putchar(str[i]);
    }
}

// Put a character at the current cursor position
void vga_putchar(char c) {
    if (c == '\n') {
        vga_newline();
    } else {
        vga_put_char_at(c, vga_current_color, vga_current_column, vga_current_row);
        if (++vga_current_column >= VGA_WIDTH) {
            vga_newline();
        }
    }
} 

// Handle a newline
void vga_newline(void) {
    vga_current_column = 0;
    if (++vga_current_row >= VGA_HEIGHT) {
        vga_current_row = VGA_HEIGHT - 1;
        vga_scroll();
    }
}

// Put a character at a specific position
void vga_put_char_at(char c, uint8_t color, size_t x, size_t y) {
    if (x >= VGA_WIDTH || y >= VGA_HEIGHT) return;
    const size_t index = y * VGA_WIDTH + x;
    vga_buffer[index] = vga_entry(c, color);
}

// Set vga_current_color
void vga_set_color(VGAColor fg, VGAColor bg) {
  vga_current_color = vga_entry_color(fg, bg);
};