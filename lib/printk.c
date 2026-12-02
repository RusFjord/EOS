#include <stdarg.h>
#include "printk.h"
#include "../drivers/screen.h"
#include "../include/types.h"

static void print_number(uint32 value, uint32 base)
{
	static const char digits[] = "0123456789abcdef";
	char buffer[10];
	uint32 count = 0;

	do {
		buffer[count++] = digits[value % base];
		value /= base;
	} while (value != 0);

	while (count > 0)
		screen_write_char(buffer[--count]);
}

static void print_decimal(int32 value)
{
	uint32 magnitude = (uint32)value;

	if (value < 0) {
		screen_write_char('-');
		magnitude = 0u - magnitude;
	}

	print_number(magnitude, 10);
}

static void print_hex(uint32 value)
{
	print_number(value, 16);
}

static void print_text(const char *text)
{
	if (!text)
		text = "(null)";
	while (*text)
		screen_write_char(*text++);
}

void printk(const char *format, ...)
{
	va_list args;

	va_start(args, format);
	while (*format) {
		char c = *format++;

		if (c != '%') {
			screen_write_char(c);
			continue;
		}

		if (!*format) {
			screen_write_char('%');
			break;
		}

		c = *format++;
		switch (c) {
		case 's':
			print_text(va_arg(args, const char *));
			break;
		case 'd':
			print_decimal(va_arg(args, int));
			break;
		case 'x':
			print_hex(va_arg(args, unsigned int));
			break;
		case 'c':
			screen_write_char((char)va_arg(args, int));
			break;
		case '%':
			screen_write_char('%');
			break;
		default:
			screen_write_char('%');
			screen_write_char(c);
		}
	}
	va_end(args);
	screen_update_cursor();
}
