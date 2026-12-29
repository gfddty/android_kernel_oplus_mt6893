// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2020 Oplus. All rights reserved.
 *
 * Frame boost private sysctls. Slide/input boost state is owned by the
 * in-tree OPLUS sched_assist implementation (kernel/sched_assist), so this
 * file deliberately does not redefine or re-register those variables.
 */

#include <linux/init.h>
#include <linux/kmemleak.h>
#include <linux/proc_fs.h>
#include <linux/sysctl.h>

#include "frame_boost.h"

int sysctl_frame_boost_enable = 1;
int sysctl_frame_boost_debug;
EXPORT_SYMBOL_GPL(sysctl_frame_boost_debug);

static struct ctl_table frame_boost_table[] = {
	{
		.procname	= "frame_boost_enabled",
		.data		= &sysctl_frame_boost_enable,
		.maxlen		= sizeof(int),
		.mode		= 0666,
		.proc_handler	= proc_dointvec,
	},
	{
		.procname	= "frame_boost_debug",
		.data		= &sysctl_frame_boost_debug,
		.maxlen		= sizeof(int),
		.mode		= 0666,
		.proc_handler	= proc_dointvec,
	},
	{ }
};

static struct ctl_table fbg_base_table[] = {
	{
		.procname	= "fbg",
		.mode		= 0555,
		.child		= frame_boost_table,
	},
	{ },
};

void fbg_sysctl_init(void)
{
	struct ctl_table_header *hdr;

	hdr = register_sysctl_table(fbg_base_table);
	if (hdr)
		kmemleak_not_leak(hdr);
}
