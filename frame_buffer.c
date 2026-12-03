#include "drivers/frame_buffer.h"
#include "drivers/io.h"

static volatile u16int *const screen = (volatile u16int *)0xB8000;
static u16int cursor_x;
static u16int cursor_y;
static u8int colour = LIGHT_GREY;

static void update_cursor(void)
{
    u16int position = cursor_y * FB_WIDTH + cursor_x;
    outb(0x3D4, 14);
    outb(0x3D5, (u8int)(position >> 8));
    outb(0x3D4, 15);
    outb(0x3D5, (u8int)position);
}

static void scroll_if_needed(void)
{
    u32int i;
    if (cursor_y < FB_HEIGHT)
        return;
    for (i = 0; i < (FB_HEIGHT - 1) * FB_WIDTH; i++)
        screen[i] = screen[i + FB_WIDTH];
    for (; i < FB_HEIGHT * FB_WIDTH; i++)
        screen[i] = ((u16int)colour << 8) | ' ';
    cursor_y = FB_HEIGHT - 1;
}

void fb_set_colour(u8int foreground, u8int background)
{
    colour = (foreground & 15) | ((background & 15) << 4);
}

void fb_clear(void)
{
    u32int i;
    for (i = 0; i < FB_WIDTH * FB_HEIGHT; i++)
        screen[i] = ((u16int)colour << 8) | ' ';
    cursor_x = 0;
    cursor_y = 0;
    update_cursor();
}

int fb_move(u16int x, u16int y)
{
    if (x >= FB_WIDTH || y >= FB_HEIGHT)
        return -1;
    cursor_x = x;
    cursor_y = y;
    update_cursor();
    return 0;
}

void fb_newline(void)
{
    cursor_x = 0;
    cursor_y++;
    scroll_if_needed();
    update_cursor();
}

void fb_backspace(void)
{
    if (cursor_x > 0) {
        cursor_x--;
    } else if (cursor_y > 0) {
        cursor_y--;
        cursor_x = FB_WIDTH - 1;
    } else {
        return;
    }
    screen[cursor_y * FB_WIDTH + cursor_x] = ((u16int)colour << 8) | ' ';
    update_cursor();
}

void fb_write_char(char c)
{
    u32int spaces;
    if (c == '\n') {
        fb_newline();
        return;
    }
    if (c == '\b') {
        fb_backspace();
        return;
    }
    if (c == '\t') {
        spaces = 4 - cursor_x % 4;
        while (spaces-- > 0)
            fb_write_char(' ');
        return;
    }
    if ((u8int)c < 32)
        return;
    screen[cursor_y * FB_WIDTH + cursor_x] = ((u16int)colour << 8) | (u8int)c;
    cursor_x++;
    if (cursor_x == FB_WIDTH) {
        cursor_x = 0;
        cursor_y++;
        scroll_if_needed();
    }
    update_cursor();
}

void fb_write(const char *text)
{
    while (*text)
        fb_write_char(*text++);
}

void fb_write_number(s32int value)
{
    char digits[10];
    u32int number;
    u32int count = 0;
    if (value < 0) {
        fb_write_char('-');
        number = 0u - (u32int)value;
    } else {
        number = (u32int)value;
    }
    do {
        digits[count++] = '0' + number % 10;
        number /= 10;
    } while (number);
    while (count > 0)
        fb_write_char(digits[--count]);
}
