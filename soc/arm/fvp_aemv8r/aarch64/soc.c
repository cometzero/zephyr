/*
 * Copyright (c) 2021-2025 Arm Limited (or its affiliates). All rights reserved.
 * SPDX-License-Identifier: Apache-2.0
 */
#include <zephyr/kernel.h>
#include <zephyr/linker/linker-defs.h>
#include <zephyr/sys/crc.h>

#if defined(CONFIG_ENABLE_IMAGE_INTEGRITY_CHECK)
static volatile __attribute__((section(".image_crc")))
uint32_t image_crc_placeholder = 0xFFFFFFFF;

static bool verify_image_crc(void)
{
    // length of the image can be obtained from linker symbol excluding CRC.
    size_t length = (__bootparams_start - __rom_region_start);

    if ((crc32_ieee((uint8_t *)__rom_region_start, length)) !=
        image_crc_placeholder) {
        return false;
    }
    return true;
}
#endif /* CONFIG_ENABLE_IMAGE_INTEGRITY_CHECK */

#if defined(CONFIG_SOC_PREP_HOOK)
void soc_prep_hook(void)
{
#if defined(CONFIG_ENABLE_IMAGE_INTEGRITY_CHECK)
	// Perform integrity check of the firmware.
	if(true != verify_image_crc())
	{
		// CRC verification of the firmware failed.
		while(1);
	}
#endif /* CONFIG_ENABLE_IMAGE_INTEGRITY_CHECK */
}
#endif /* CONFIG_SOC_PREP_HOOK */

#ifdef CONFIG_SOC_FVP_AEMV8R_SIMULATE_CPU_PM

/*
 * fvp can work on the mode that all core run together when it start.
 * So an implementation for FVP is needed.
 */
int pm_cpu_on(unsigned long cpuid, uintptr_t entry_point)
{
	return 0;
}

#endif
