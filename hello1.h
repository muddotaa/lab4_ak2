#ifndef HELLO1_H
#define HELLO1_H

#include <linux/types.h>
#include <linux/list.h>
#include <linux/ktime.h>

struct event_entry {
    struct list_head list;
    ktime_t time;
};

void print_hello(uint count);
void print_events(void);

#endif
