/*
*  kernel.c
*/
#include "../drivers/screen.h"
#include "gdt.h"

void kmain(void)
{
	const char *str = "EOS, version 0.0.1";

	gdt_init();
	screen_init();

	/* Вывод наименования ОС и версии ядра */
	while (*str)
		putchar(*str++);
	
	return;
}
