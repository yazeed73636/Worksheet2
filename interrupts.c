#include "drivers/interrupts.h"
#include "drivers/pic.h"
#include "drivers/keyboard.h"
#include "drivers/input.h"
#include "drivers/io.h"
#include "drivers/frame_buffer.h"
#include "drivers/hardware_interrupt_enabler.h"

struct idt_entry {
    u16int offset_low;
    u16int selector;
    u8int reserved;
    u8int attributes;
    u16int offset_high;
} __attribute__((packed));

struct idt_pointer {
    u16int limit;
    u32int address;
} __attribute__((packed));

static struct idt_entry idt[256];
static struct idt_pointer pointer;
static u32int echo_length;
extern u32int interrupt_stub_table[256];
extern void load_idt(const struct idt_pointer *address);

void interrupts_install_idt(void)
{
    u32int i;
    u32int address;
    disable_hardware_interrupts();
    for (i = 0; i < 256; i++) {
        address = interrupt_stub_table[i];
        idt[i].offset_low = address & 0xFFFF;
        idt[i].offset_high = address >> 16;
        idt[i].selector = 0x08;
        idt[i].reserved = 0;
        idt[i].attributes = 0x8E;
    }
    pointer.limit = sizeof(idt) - 1;
    pointer.address = (u32int)idt;
    load_idt(&pointer);
    input_init();
    keyboard_init();
    echo_length = 0;
    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);
}

static void echo_character(u8int c)
{
    if (c == '\b') {
        if (echo_length) {
            fb_backspace();
            echo_length--;
        }
    } else if (c == '\n') {
        fb_newline();
        echo_length = 0;
    } else if (c >= 32 && c <= 126) {
        fb_write_char((char)c);
        echo_length++;
    }
}

void interrupt_handler(struct interrupt_frame *frame)
{
    u8int c;
    if (frame->interrupt < 32) {
        fb_set_colour(WHITE, RED);
        fb_write("\nCPU exception: ");
        fb_write_number((s32int)frame->interrupt);
        fb_write("\nExecution stopped.\n");
        disable_hardware_interrupts();
        for (;;)
            __asm__ volatile ("hlt");
    }
    if (frame->interrupt == PIC_1_OFFSET + 1) {
        while (inb(0x64) & 1) {
            c = keyboard_scan_code_to_ascii(keyboard_read_scan_code());
            if (c && input_push(c) && keyboard_echo_enabled())
                echo_character(c);
        }
    }
    pic_acknowledge(frame->interrupt);
}
