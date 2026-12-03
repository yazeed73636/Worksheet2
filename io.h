#ifndef IO_H
#define IO_H

#include "drivers/types.h"

void outb(u16int port, u8int value);
u8int inb(u16int port);

#endif
