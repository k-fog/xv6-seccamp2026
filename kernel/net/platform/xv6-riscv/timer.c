#include <stdio.h>
#include <errno.h>
#include <sys/time.h>

#include "platform.h"

#include "util.h"

struct timer {
    struct timer *next;
    struct timeval interval;
    struct timeval last;
    void (*handler)(void);
};

static struct timer *timers;

int
timer_register(struct timeval interval, void (*handler)(void))
{
    struct timer *timer;

    timer = memory_alloc(sizeof(*timer));
    if (!timer) {
        errorf("memory_alloc() failure");
        return -1;
    }
    timer->interval = interval;
    gettimeofday(&timer->last, NULL);
    timer->handler = handler;
    timer->next = timers;
    timers = timer;
    infof("success, interval={%d, %d}", interval.tv_sec, interval.tv_usec);
    return 0;
}

void
timer_irq_handler(unsigned int irq, void *arg)
{
    struct timer *timer;
    struct timeval now, diff;

    (void)irq;
    (void)arg;
    gettimeofday(&now, NULL);
    for (timer = timers; timer; timer = timer->next) {
        timersub(&now, &timer->last, &diff);
        if (timercmp(&timer->interval, &diff, <) != 0) { /* true (!0) or false (0) */
            timer->handler();
            timer->last = now;
        }
    }
}

int
timer_init(void)
{
    return 0;
}

int
timer_run(void)
{
    return 0;
}

int
timer_shutdown(void)
{
    return 0;
}

