#include <linux/module.h>
#include <linux/printk.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include "hello1.h"

MODULE_LICENSE("Dual BSD/GPL");

struct hello_event {
    struct list_head list;
    ktime_t time;
};

static LIST_HEAD(events_list);

void print_hello(unsigned int n)
{
    struct hello_event *event;

    event = kmalloc(sizeof(*event), GFP_KERNEL);
    if (!event) {
        pr_err("kmalloc failed\n");
        return;
    }

    event->time = ktime_get();
    list_add_tail(&event->list, &events_list);

    pr_info("Hello, world!\n");
}
EXPORT_SYMBOL(print_hello);

void print_events(void)
{
    struct hello_event *event, *tmp;

    list_for_each_entry_safe(event, tmp, &events_list, list) {
        pr_info("Event time: %lld ns\n", ktime_to_ns(event->time));
        list_del(&event->list);
        kfree(event);
    }
}
EXPORT_SYMBOL(print_events);
