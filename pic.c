#include "drivers/pic.h"
#include "drivers/io.h"

static void pic_write(u16int port, u8int value)
{
    outb(port, value);
    outb(0x80, 0);
}

void pic_remap(u8int first, u8int second)
{
    pic_write(0x21, 0xFF);
    pic_write(0xA1, 0xFF);
    pic_write(0x20, 0x11);
    pic_write(0xA0, 0x11);
    pic_write(0x21, first);
    pic_write(0xA1, second);
    pic_write(0x21, 4);
    pic_write(0xA1, 2);
    pic_write(0x21, 1);
    pic_write(0xA1, 1);
    /* only keyboard irq1 is unmasked */
    outb(0x21, 0xFD);
    outb(0xA1, 0xFF);
}

void pic_acknowledge(u32int interrupt)
{
    if (interrupt >= PIC_2_OFFSET && interrupt < PIC_2_OFFSET + 8)
        outb(0xA0, 0x20);
    if (interrupt >= PIC_1_OFFSET && interrupt < PIC_2_OFFSET + 8)
        outb(0x20, 0x20);
}
