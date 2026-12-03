#ifndef PIC_H
#define PIC_H

#include "drivers/types.h"

#define PIC_1_OFFSET 0x20
#define PIC_2_OFFSET 0x28

void pic_remap(u8int first, u8int second);
void pic_acknowledge(u32int interrupt);

#endif
