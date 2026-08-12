#ifndef TIMER_H
#define TIMER_H

#include <sys/time.h>

extern void
timer_irq_handler(unsigned int irq, void *arg);

extern int
timer_register(struct timeval interval, void (*handler)(void));

extern int
timer_init(void);
extern int
timer_run(void);
extern int
timer_shutdown(void);

#endif
