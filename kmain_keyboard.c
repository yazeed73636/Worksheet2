#include "drivers/frame_buffer.h"
#include "drivers/interrupts.h"
#include "drivers/keyboard.h"
#include "drivers/input.h"
#include "drivers/hardware_interrupt_enabler.h"

void kmain(void)
{
    fb_clear();
    fb_set_colour(CYAN, BLACK);
    fb_write("Worksheet 2 Part 2 - Keyboard display\n\n");
    fb_set_colour(LIGHT_GREY, BLACK);
    fb_write("Type text. Enter starts a line; Backspace removes a character.\n\n");
    interrupts_install_idt();
    keyboard_set_echo(1);
    enable_hardware_interrupts();
    for (;;)
        (void)getc();
}
