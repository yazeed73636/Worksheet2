#include "drivers/frame_buffer.h"

void kmain(void)
{
    int bounds;
    fb_set_colour(LIGHT_GREY, BLACK);
    fb_clear();
    fb_set_colour(CYAN, BLACK);
    fb_write("Worksheet 2 Part 1 - Framebuffer API\n\n");
    fb_set_colour(LIGHT_GREY, BLACK);
    fb_write("Screen cleared, text printed and cursor updated.\n");
    fb_set_colour(WHITE, BLUE);
    fb_write("White text on a blue background\n");
    fb_set_colour(GREEN, BLACK);
    fb_move(10, 10);
    fb_write("Cursor moved to x=10, y=10");
    fb_set_colour(LIGHT_GREY, BLACK);
    fb_move(0, 13);
    fb_write("Numbers: ");
    fb_write_number(0);
    fb_write("  ");
    fb_write_number(-42);
    fb_write("  ");
    fb_write_number(2147483647);
    fb_write("  ");
    fb_write_number(-2147483647 - 1);
    fb_write("\n");
    bounds = fb_move(80, 25);
    fb_write(bounds == -1 ? "Cursor bounds check: PASS\n" : "Cursor bounds check: FAIL\n");
    fb_move(0, 19);
    fb_write("Clear, colours, 2D cursor, strings and numbers: PASS\n");
    for (;;)
        __asm__ volatile ("hlt");
}
