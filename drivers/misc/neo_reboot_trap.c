// SPDX-License-Identifier: GPL-2.0-only
/*
 * Bring-up aid: turn every reboot/halt/power-off into a panic, so that the
 * Qualcomm minidump (rawdump) keeps the log of a boot that restarts cleanly.
 * Not for normal builds: load it only in test flash sets.
 */
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/notifier.h>
#include <linux/reboot.h>
#include <linux/sched.h>
#include <linux/sched/task.h>
#include <linux/sysrq.h>
#include <linux/workqueue.h>

/* neo_reboot_trap.panic_after=N (kernel cmdline): panic N s after load, for hangs */
static unsigned int panic_after;
module_param(panic_after, uint, 0444);

static void neo_panic_after_fn(struct work_struct *w)
{
	pr_emerg("neo_reboot_trap: timed panic after %u s: blocked tasks, CPU backtraces\n",
		 panic_after);
	handle_sysrq('w');
	handle_sysrq('l');
	panic("neo_reboot_trap: timed panic after %u s", panic_after);
}
static DECLARE_DELAYED_WORK(neo_panic_after_work, neo_panic_after_fn);

static int neo_reboot_trap(struct notifier_block *nb, unsigned long code, void *arg)
{
	const char *cmd = arg;
	struct task_struct *p;

	rcu_read_lock();
	p = rcu_dereference(current->real_parent);
	pr_emerg("neo_reboot_trap: %s cmd='%s' by %s[%d] (parent %s[%d])\n",
		 code == SYS_RESTART ? "restart" : code == SYS_HALT ? "halt" : "power_off",
		 cmd ? cmd : "", current->comm, task_pid_nr(current),
		 p ? p->comm : "?", p ? task_pid_nr(p) : -1);
	rcu_read_unlock();
	dump_stack();
	panic("neo_reboot_trap: reboot requested (%s) by %s", cmd ? cmd : "", current->comm);
	return NOTIFY_DONE;
}

static struct notifier_block neo_reboot_nb = {
	.notifier_call = neo_reboot_trap,
	.priority = INT_MAX,	/* before anything clears the download-mode cookie */
};

static int __init neo_reboot_trap_init(void)
{
	pr_info("neo_reboot_trap: armed, panic_after=%u\n", panic_after);
	if (panic_after)
		schedule_delayed_work(&neo_panic_after_work, msecs_to_jiffies(panic_after * 1000));
	return register_reboot_notifier(&neo_reboot_nb);
}
module_init(neo_reboot_trap_init);

MODULE_DESCRIPTION("Panic on reboot (bring-up minidump aid)");
MODULE_LICENSE("GPL");
