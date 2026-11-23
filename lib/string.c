#include "string.h"
#include "../include/constants.h"
#include "../drivers/screen.h"

void print_string(uint8 row, uint8 col, const char* str) {

	volatile uint16* video_memory = (volatile uint16*)VIDEO_MEMORY_ADDRESS;
    uint32 i = row * MAX_COLS + col;
    uint32 j = 0;
    while(str[j] != '\0') {
		video_memory[i++] = (DEFAULT_COLOR_ATTR << 8) | (uint8)str[j];
		++j;
	}

	set_cursor(row, col + j);
}