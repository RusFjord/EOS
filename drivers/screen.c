#include "screen.h"
#include "../lib/ports.h"
#include "../include/constants.h"
#include "../include/types.h"

void init_cursor(uint8 cursor_start, uint8 cursor_end); 

static uint8 cur_row;
static uint8 cur_col;

void screen_init() {

    clear_screen();
	init_cursor(14, 15);
}

void clear_screen() {

    volatile uint16* video_memory = (volatile uint16*)VIDEO_MEMORY_ADDRESS;
	uint16 i;
	for (i = 0; i < MAX_COLS * MAX_ROWS; i++)
		video_memory[i] = (DEFAULT_COLOR_ATTR << 8) | SPACE_CHAR;

	cur_row = 0;
	cur_col = 0;
	set_cursor(cur_row, cur_col);
}

static void scroll(void)
{
	volatile uint16 *video_memory = (volatile uint16 *)VIDEO_MEMORY_ADDRESS;
	uint16 i;

	for (i = 0; i < (MAX_ROWS - 1) * MAX_COLS; i++)
		video_memory[i] = video_memory[i + MAX_COLS];

	for (; i < MAX_ROWS * MAX_COLS; i++)
		video_memory[i] = (DEFAULT_COLOR_ATTR << 8) | SPACE_CHAR;

	cur_row = MAX_ROWS - 1;
}

void screen_write_char(char c)
{
	volatile uint16 *video_memory = (volatile uint16 *)VIDEO_MEMORY_ADDRESS;

	switch (c) {
	case '\n':
		cur_col = 0;
		cur_row++;
		break;
	case '\r':
		cur_col = 0;
		break;
	case '\b':
		if (cur_col > 0) {
			cur_col--;
			video_memory[cur_row * MAX_COLS + cur_col] =
				(DEFAULT_COLOR_ATTR << 8) | SPACE_CHAR;
		}
		break;
	case '\t':
		cur_col = ((cur_col / 5) + 1) * 5;
		break;
	default:
		video_memory[cur_row * MAX_COLS + cur_col] =
			(DEFAULT_COLOR_ATTR << 8) | (uint8)c;
		cur_col++;
		break;
	}

	if (cur_col >= MAX_COLS) {
		cur_col = 0;
		cur_row++;
	}
	if (cur_row >= MAX_ROWS)
		scroll();
}

void screen_update_cursor(void)
{
	set_cursor(cur_row, cur_col);
}

void putchar(char c)
{
	screen_write_char(c);
	screen_update_cursor();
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
