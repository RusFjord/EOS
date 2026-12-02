/*
*  kernel.c
*/
#include "../drivers/screen.h"
#include "../lib/printk.h"
#include "gdt.h"

void kmain(void)
{
	gdt_init();
	screen_init();

	/* Вывод наименования ОС и версии ядра */
	printk("%s", "EOS, version 0.0.1");
	
	return;
}
