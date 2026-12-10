/* arch/arm/mach-msm/io_footprint.h
 * Copyright (C) 2012 HTC Corporation.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#include <linux/atomic.h>
#include <linux/export.h>
#include <linux/kernel.h>
#include <linux/memory_alloc.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/string.h>
#include <asm/io.h>
#include <asm-generic/sizes.h>
#include <mach/memory.h>
#include <mach/system.h>
#include <mach/msm_iomap.h>


struct io_footprint {
	void *caller;
	void *data;
	unsigned done;
};
struct io_footprint *io_footprints = (struct io_footprint *)(CPU_FOOT_PRINT_BASE + 0x7C);

noinline void io_footprint_start(void *data)
{
	int cpu = raw_smp_processor_id();

	io_footprints[cpu].caller = __builtin_return_address(0);
	io_footprints[cpu].data = data;
	io_footprints[cpu].done = 0;

	mb();
}
EXPORT_SYMBOL(io_footprint_start);

inline void io_footprint_end(void)
{
	io_footprints[raw_smp_processor_id()].done = 1;

	mb();
}
EXPORT_SYMBOL(io_footprint_end);
