#include <zephyr/init.h>
#include <zephyr/sys/printk.h>

static int scratch_rpi_pico_init(void)
{
	printk("Hello from scratch_rpi_pico board initialization!\n");
	printk("Board Initialized!\n");
	return 0;
}

SYS_INIT(scratch_rpi_pico_init, APPLICATION, 0);
