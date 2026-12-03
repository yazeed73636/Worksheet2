#ifndef INTERRUPTS_H
#define INTERRUPTS_H

#include "drivers/types.h"

struct interrupt_frame {
    u32int gs, fs, es, ds;
    u32int edi, esi, ebp, esp;
    u32int ebx, edx, ecx, eax;
    u32int interrupt, error_code;
    u32int eip, cs, eflags;
};

void interrupts_install_idt(void);
void interrupt_handler(struct interrupt_frame *frame);

#endif
