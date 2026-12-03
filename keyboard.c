#include "drivers/keyboard.h"
#include "drivers/io.h"

static int left_shift;
static int right_shift;
static int caps_lock;
static int extended;
static int echo_enabled;

static const char normal[58] = {
    0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b', '\t',
    'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n', 0,
    'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\',
    'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' '
};

static const char shifted[58] = {
    0, 0, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b', '\t',
    'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n', 0,
    'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~', 0, '|',
    'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0, '*', 0, ' '
};

void keyboard_init(void)
{
    u32int i;
    left_shift = right_shift = caps_lock = extended = echo_enabled = 0;
    for (i = 0; i < 256 && (inb(0x64) & 1); i++)
        (void)inb(0x60);
}

u8int keyboard_read_scan_code(void)
{
    return inb(0x60);
}

void keyboard_set_echo(int enabled)
{
    echo_enabled = enabled;
}

int keyboard_echo_enabled(void)
{
    return echo_enabled;
}

u8int keyboard_scan_code_to_ascii(u8int scan_code)
{
    int shift;
    char c;
    if (scan_code == 0xE0 || scan_code == 0xE1) {
        extended = 1;
        return 0;
    }
    if (extended) {
        extended = 0;
        return 0;
    }
    if (scan_code == 0x2A || scan_code == 0xAA) {
        left_shift = scan_code == 0x2A;
        return 0;
    }
    if (scan_code == 0x36 || scan_code == 0xB6) {
        right_shift = scan_code == 0x36;
        return 0;
    }
    if (scan_code & 0x80)
        return 0;
    if (scan_code == 0x3A) {
        caps_lock = !caps_lock;
        return 0;
    }
    if (scan_code >= sizeof(normal))
        return 0;
    c = normal[scan_code];
    shift = left_shift || right_shift;
    if (c >= 'a' && c <= 'z')
        return shift != caps_lock ? c - 'a' + 'A' : c;
    return shift ? shifted[scan_code] : c;
}
