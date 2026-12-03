#ifndef FRAME_BUFFER_H
#define FRAME_BUFFER_H

#include "drivers/types.h"

#define FB_WIDTH 80
#define FB_HEIGHT 25

void fb_clear(void);
void fb_set_colour(u8int foreground, u8int background);
int fb_move(u16int x, u16int y);
void fb_write_char(char c);
void fb_write(const char *text);
void fb_write_number(s32int value);
void fb_newline(void);
void fb_backspace(void);

#endif
