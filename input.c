#include "drivers/input.h"
#include "drivers/frame_buffer.h"
#include "drivers/hardware_interrupt_enabler.h"

#define INPUT_SIZE 256

static u8int input_buffer[INPUT_SIZE];
static volatile u32int head;
static volatile u32int tail;
static volatile u32int dropped;
static u32int reported_drops;

void input_init(void)
{
    head = tail = dropped = 0;
    reported_drops = 0;
}

int input_push(u8int c)
{
    u32int next = (head + 1) % INPUT_SIZE;
    if (next == tail) {
        dropped++;
        return 0;
    }
    input_buffer[head] = c;
    head = next;
    return 1;
}

u32int input_dropped(void)
{
    return dropped;
}

int getc(void)
{
    u32int flags;
    int c;
    for (;;) {
        flags = interrupts_save_and_disable();
        if (head != tail) {
            c = input_buffer[tail];
            tail = (tail + 1) % INPUT_SIZE;
            interrupts_restore(flags);
            return c;
        }
        if (!(flags & 0x200)) {
            interrupts_restore(flags);
            return -1;
        }
        /* sti and hlt are adjacent to avoid losing a keyboard wakeup */
        wait_for_interrupt();
    }
}

int readline(char *buffer, u32int size)
{
    u32int length = 0;
    u32int extra = 0;
    u32int flags;
    int lost;
    int c;
    if (!buffer || size == 0)
        return -1;
    buffer[0] = 0;
    for (;;) {
        c = getc();
        if (c < 0)
            return -1;
        if (c == '\n') {
            fb_newline();
            buffer[length] = 0;
            flags = interrupts_save_and_disable();
            lost = dropped != reported_drops;
            reported_drops = dropped;
            interrupts_restore(flags);
            if (lost)
                return -3;
            return extra ? -2 : (int)length;
        }
        if (c == '\b') {
            if (extra) {
                extra--;
            } else if (length) {
                length--;
                buffer[length] = 0;
                fb_backspace();
            }
        } else if (c >= 32 && c <= 126) {
            if (length + 1 < size && extra == 0) {
                buffer[length++] = (char)c;
                buffer[length] = 0;
                fb_write_char((char)c);
            } else {
                extra++;
            }
        }
    }
}
