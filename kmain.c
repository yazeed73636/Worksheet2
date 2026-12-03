#include "source/terminal.h"
#include "drivers/frame_buffer.h"
#include "drivers/interrupts.h"
#include "drivers/keyboard.h"
#include "drivers/hardware_interrupt_enabler.h"

void kmain(void)
{
    fb_set_colour(LIGHT_GREY, BLACK);
    fb_clear();
    fb_set_colour(CYAN, BLACK);
    fb_write("Tiny OS 1.0\n");
    fb_set_colour(LIGHT_GREY, BLACK);
    fb_write("Type help for commands.\n\n");
    interrupts_install_idt();
    keyboard_set_echo(0);
    enable_hardware_interrupts();
    terminal_run();
}
