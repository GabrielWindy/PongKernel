#include <stdint.h>
#include <stddef.h>

#define VGA_ADDRESS 0xB8000
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

typedef enum {
    VGA_COLOR_BLACK = 0,
    VGA_COLOR_BLUE = 1,
    VGA_COLOR_GREEN = 2,
    VGA_COLOR_CYAN = 3,
    VGA_COLOR_RED = 4,
    VGA_COLOR_MAGENTA = 5,
    VGA_COLOR_BROWN = 6,
    VGA_COLOR_LIGHT_GRAY = 7,
    VGA_COLOR_DARK_GRAY = 8,
    VGA_COLOR_LIGHT_BLUE = 9,
    VGA_COLOR_LIGHT_GREEN = 10,
    VGA_COLOR_LIGHT_CYAN = 11,
    VGA_COLOR_LIGHT_RED = 12,
    VGA_COLOR_LIGHT_MAGENTA = 13,
    VGA_COLOR_YELLOW = 14,
    VGA_COLOR_WHITE = 15
} VGAColor;

static inline uint8_t vga_entry_color(VGAColor fg, VGAColor bg) {
    return (bg << 4) | (fg & 0x0F);
}

static inline uint16_t vga_entry(char c, uint8_t color) {
    return (uint16_t)c | ((uint16_t)color << 8);
}

static uint16_t* vga_buffer = (uint16_t*) VGA_ADDRESS;
static uint8_t  vga_current_color;
static size_t   vga_current_row;
static size_t   vga_current_column;

// Put a character at a specific position
void vga_put_char_at(char c, uint8_t color, size_t x, size_t y);

// Scroll the screen up by one line
static void vga_scroll(void) {
    for (size_t y = 1; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            vga_buffer[(y-1) * VGA_WIDTH + x] = vga_buffer[y * VGA_WIDTH + x];
        }
    }
    // Clear the last line
    uint16_t blank = vga_entry(' ', vga_current_color);
    for (size_t x = 0; x < VGA_WIDTH; x++) {
        vga_buffer[(VGA_HEIGHT-1) * VGA_WIDTH + x] = blank;
    }
}

// Handle a newline
void vga_newline(void);

// Put a character at the current cursor position
void vga_putchar(char c);

// Print a null-terminated string
void vga_print(const char* str);

// Example initialization
void vga_initialize(void);

// Set vga_current_color
void vga_set_color(VGAColor fg, VGAColor bg);