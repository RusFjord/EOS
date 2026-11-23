#include "screen.h"
#include "../lib/ports.h"
#include "../include/constants.h"
#include "../include/types.h"

void init_cursor(uint8 cursor_start, uint8 cursor_end); 

void screen_init() {

    clear_screen();
	init_cursor(14, 15);
    set_cursor(0, 0);
}

void clear_screen() {

    volatile uint16* video_memory = (volatile uint16*)VIDEO_MEMORY_ADDRESS;
	uint16 i;
	for (i = 0; i < MAX_COLS * MAX_ROWS; i++)
		video_memory[i] = (DEFAULT_COLOR_ATTR << 8) | SPACE_CHAR;
}

void init_cursor(uint8 cursor_start, uint8 cursor_end) {

	outb(0x3D4, 0x0A);
	outb(0x3D5, (inb(0x3D5) & 0xC0) | cursor_start);
	outb(0x3D4, 0x0B);
	outb(0x3D5, (inb(0x3D5) & 0xE0) | cursor_end);
}

void set_cursor(uint8 row, uint8 col) {

	uint16 pos = row * MAX_COLS + col;

	outb(0x3D4, 0x0F);
	outb(0x3D5, (uint8) (pos & 0xFF));
	outb(0x3D4, 0x0E);
	outb(0x3D5, (uint8) ((pos >> 8) & 0xFF));

}
