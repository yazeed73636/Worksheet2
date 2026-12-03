#include "source/functions.h"
#include "drivers/frame_buffer.h"

void kmain(void)
{
    fb_clear();
    fb_set_colour(CYAN, BLACK);
    fb_write("Worksheet 2 Part 1 - Calling C from assembly\n\n");
    fb_set_colour(LIGHT_GREY, BLACK);
    fb_write("sum_of_three(1, 2, 3) = ");
    fb_write_number(sum_result);
    fb_write("\nmultiply(6, 7) = ");
    fb_write_number(multiply_result);
    fb_write("\nmaximum(17, 9) = ");
    fb_write_number(maximum_result);
    fb_write("\n\n");
    if (sum_result == 6 && multiply_result == 42 && maximum_result == 17)
        fb_write("C function checks: PASS\n");
    else
        fb_write("C function checks: FAIL\n");
    for (;;)
        __asm__ volatile ("hlt");
}
