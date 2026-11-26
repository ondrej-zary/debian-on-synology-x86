// SPDX-License-Identifier: GPL-2.0+
/*
 * Synology x86 NAS LEDs driver
 *
 * Inspired by platform/x86/meraki-mx100.c
 *
 * Copyright (C) 2026 Ondrej Zary <linux@zary.sk>
 */

#define pr_fmt(fmt)	KBUILD_MODNAME ": " fmt

#include <linux/dmi.h>
#include <linux/err.h>
#include <linux/gpio/machine.h>
#include <linux/leds.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/printk.h>

static const struct gpio_led synology_leds[] = {
	{ .name = "synology:green:hdd1"	},
	{ .name = "synology:amber:hdd1" },
	{ .name = "synology:green:hdd2" },
	{ .name = "synology:amber:hdd2"	},
	{ .name = "synology:green:hdd3" },
	{ .name = "synology:amber:hdd3"	},
	{ .name = "synology:green:hdd4" },
	{ .name = "synology:amber:hdd4" },
};

static const struct gpio_led_platform_data synology_leds_pdata = {
	.num_leds	= ARRAY_SIZE(synology_leds),
	.leds		= synology_leds,
};

#define GPIO_ICH_DRIVER_NAME "gpio_ich"

static struct gpiod_lookup_table synology_leds_table = {
	.dev_id = "leds-gpio",
	.table = {
		GPIO_LOOKUP_IDX(GPIO_ICH_DRIVER_NAME, 16, NULL, 0, GPIO_ACTIVE_HIGH),
		GPIO_LOOKUP_IDX(GPIO_ICH_DRIVER_NAME, 18, NULL, 1, GPIO_ACTIVE_HIGH),
		GPIO_LOOKUP_IDX(GPIO_ICH_DRIVER_NAME, 20, NULL, 2, GPIO_ACTIVE_HIGH),
		GPIO_LOOKUP_IDX(GPIO_ICH_DRIVER_NAME, 32, NULL, 3, GPIO_ACTIVE_HIGH),
		GPIO_LOOKUP_IDX(GPIO_ICH_DRIVER_NAME, 33, NULL, 4, GPIO_ACTIVE_HIGH),
		GPIO_LOOKUP_IDX(GPIO_ICH_DRIVER_NAME, 34, NULL, 5, GPIO_ACTIVE_HIGH),
		GPIO_LOOKUP_IDX(GPIO_ICH_DRIVER_NAME, 49, NULL, 6, GPIO_ACTIVE_HIGH),
		GPIO_LOOKUP_IDX(GPIO_ICH_DRIVER_NAME, 55, NULL, 7, GPIO_ACTIVE_HIGH),
		{}
	}
};

static const struct dmi_system_id synology_systems[] __initconst = {
	{
		.ident = "DS411+",	/* DS411+II is the same with faster CPU */
		.matches = {
			/* Synology did not put anything in DMI strings */
			DMI_EXACT_MATCH(DMI_BOARD_NAME, "To be filled by O.E.M."),
			/* so match BIOS version and date */
			DMI_EXACT_MATCH(DMI_BIOS_VENDOR, "American Megatrends Inc."),
			DMI_EXACT_MATCH(DMI_BIOS_VERSION, "080016 "),
			DMI_EXACT_MATCH(DMI_BIOS_DATE, "05/21/2012"),
		},
	},
	{}
};
MODULE_DEVICE_TABLE(dmi, synology_systems);

static struct platform_device *synology_leds_pdev;

static int __init synology_init(void)
{
	int err;

	const struct dmi_system_id *dmi = dmi_first_match(synology_systems);

	if (!dmi)
		return -ENODEV;

	pr_info("Detected Synology NAS %s\n", dmi->ident);

	gpiod_add_lookup_table(&synology_leds_table);

	synology_leds_pdev = platform_device_register_data(NULL,
		"leds-gpio", PLATFORM_DEVID_NONE, &synology_leds_pdata,
		sizeof(synology_leds_pdata));
	err = PTR_ERR_OR_ZERO(synology_leds_pdev);
	if (err) {
		pr_err("error registering platform device: %pe\n", synology_leds_pdev);
		goto err_unregister;
	}

	return 0;

err_unregister:
	gpiod_remove_lookup_table(&synology_leds_table);
	return err;
}
module_init(synology_init);

static void __exit synology_exit(void)
{
	platform_device_unregister(synology_leds_pdev);
	gpiod_remove_lookup_table(&synology_leds_table);
}
module_exit(synology_exit);

MODULE_AUTHOR("Ondrej Zary <linux@zary.sk>");
MODULE_DESCRIPTION("Synology x86 NAS Platform Driver");
MODULE_LICENSE("GPL");
