/*
 * SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
 * affiliates <open-source-office@arm.com></text>
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdint.h>
#include <zephyr/kernel.h>
#include <zephyr/arch/cpu.h>

#include <zephyr/drivers/pfdi/pfdi.h>
#include <zephyr/linker/linker-defs.h>
#include <zephyr/sys/crc.h>

#ifdef CONFIG_ASPEN_IMAGE_CRC
extern uint8_t __aspen_crc_end[];
static const volatile uint32_t aspen_image_crc
	__attribute__((section(".aspen_image_crc"))) = UINT32_MAX;

void soc_prep_hook(void)
{
	size_t length = (uintptr_t)__aspen_crc_end - (uintptr_t)__rom_region_start;

	if (crc32_ieee((const uint8_t *)__rom_region_start, length) != aspen_image_crc) {
		for (;;) {
			__asm__ volatile("wfe");
		}
	}
}
#endif

void soc_per_core_init_hook(void)
{
#if CONFIG_PFDI_OOR_ENABLE
	/* Running PFDI OOR on the primary core is too early */
	if (arch_curr_cpu()->id != 0) {
		pfdi_oor();
	}
#endif
}
