#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "drivers/types.h"

void keyboard_init(void);
u8int keyboard_read_scan_code(void);
u8int keyboard_scan_code_to_ascii(u8int scan_code);
void keyboard_set_echo(int enabled);
int keyboard_echo_enabled(void);

#endif
