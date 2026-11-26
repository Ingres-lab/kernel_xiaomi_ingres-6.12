// SPDX-License-Identifier: GPL-2.0-only
/*
 * Bring-up aid (ingres 6.12): walk the PM core's dpm_list and report entries
 * whose struct device looks freed (kobject not initialised or refcount 0),
 * with their neighbours, to find the driver that left a freed device on the
 * list (dpm_prepare -> get_device on it: "kobject is not initialized",
 * "refcount_t: addition on 0", then a NULL write in mutex_lock -> panic on
 * every suspend).
 *
 * dpm_list is static; pass its address from /proc/kallsyms:
 *   insmod neo_dpmdump.ko list=0x$(grep -w dpm_list /proc/kallsyms | cut -d' ' -f1)
 * Racy by design (no dpm_list_mtx); read-only.
 */
#include <linux/module.h>
#include <linux/device.h>
#include <linux/list.h>
#include <linux/kobject.h>

static unsigned long list;
module_param(list, ulong, 0444);
static bool all;
module_param(all, bool, 0444);

static const char *safe_name(struct device *dev)
{
	if (!dev->kobj.state_initialized || !dev->kobj.name)
		return "(uninit)";
	return dev->kobj.name;
}

static void show(const char *tag, int i, struct device *dev)
{
	pr_info("neo_dpmdump: %s #%d dev=%px init=%u ref=%u name=%s drv=%s parent=%s\n",
		tag, i, dev, dev->kobj.state_initialized,
		kref_read(&dev->kobj.kref), safe_name(dev),
		dev->driver ? dev->driver->name : "-",
		dev->parent ? safe_name(dev->parent) : "-");
}

static int __init neo_dpmdump_init(void)
{
	struct list_head *head = (struct list_head *)list, *pos;
	struct device *dev, *prev = NULL;
	int i = 0, bad = 0;

	if (!head)
		return -EINVAL;

	for (pos = head->next; pos != head && i < 20000; pos = pos->next, i++) {
		dev = container_of(pos, struct device, power.entry);
		if (all)
			show("dev", i, dev);
		if (!dev->kobj.state_initialized || !kref_read(&dev->kobj.kref)) {
			bad++;
			if (prev)
				show("prev", i - 1, prev);
			show("BAD ", i, dev);
			if (pos->next != head)
				show("next", i + 1,
				     container_of(pos->next, struct device, power.entry));
		}
		prev = dev;
	}
	pr_info("neo_dpmdump: %d entries, %d bad\n", i, bad);
	return -EAGAIN; /* report only, do not stay loaded */
}
module_init(neo_dpmdump_init);

MODULE_DESCRIPTION("Report freed devices left on dpm_list (bring-up aid)");
MODULE_LICENSE("GPL");
