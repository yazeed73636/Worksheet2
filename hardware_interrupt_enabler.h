#ifndef HARDWARE_INTERRUPT_ENABLER_H
#define HARDWARE_INTERRUPT_ENABLER_H

#include "drivers/types.h"

void enable_hardware_interrupts(void);
void disable_hardware_interrupts(void);
u32int interrupts_save_and_disable(void);
void interrupts_restore(u32int flags);
void wait_for_interrupt(void);

#endif
