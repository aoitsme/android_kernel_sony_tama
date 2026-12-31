/*
 * Dummy sched_boost support for PELT builds.
 *
 * The real scheduler boost implementation depends on WALT. When WALT is
 * disabled, keep the userspace visible sched_boost sysctl and
 * sched_set_boost() API as no-ops so userspace does not fail probing them.
 */

#include <linux/sysctl.h>

#include "sched.h"

unsigned int sysctl_sched_boost;

int sched_set_boost(int type)
{
	if (type < NO_BOOST || type > RESTRAINED_BOOST)
		return -EINVAL;

	sysctl_sched_boost = type;
	return 0;
}

int sched_boost_handler(struct ctl_table *table, int write,
			void __user *buffer, size_t *lenp, loff_t *ppos)
{
	return proc_dointvec_minmax(table, write, buffer, lenp, ppos);
}
