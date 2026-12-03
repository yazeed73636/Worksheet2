#ifndef INPUT_H
#define INPUT_H

#include "drivers/types.h"

void input_init(void);
int input_push(u8int c);
int getc(void);
int readline(char *buffer, u32int size);
u32int input_dropped(void);

#endif
