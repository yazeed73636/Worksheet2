#include "source/terminal.h"
#include "drivers/frame_buffer.h"
#include "drivers/input.h"

struct command {
    const char *name;
    void (*function)(char *args);
};

static int equal(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

static void command_echo(char *args)
{
    fb_write(args);
    fb_newline();
}

static void command_clear(char *args)
{
    if (*args)
        fb_write("Usage: clear\n");
    else
        fb_clear();
}

static void command_help(char *args)
{
    (void)args;
    fb_write("help         show available commands\n");
    fb_write("echo [text]  display text\n");
    fb_write("clear        clear the screen\n");
    fb_write("version      show the OS version\n");
}

static void command_version(char *args)
{
    (void)args;
    fb_write("Tiny OS 1.0 (32-bit x86)\n");
}

static const struct command commands[] = {
    {"help", command_help},
    {"echo", command_echo},
    {"clear", command_clear},
    {"version", command_version}
};

void terminal_run(void)
{
    char line[128];
    char *name;
    char *args;
    u32int i;
    int result;
    for (;;) {
        fb_set_colour(GREEN, BLACK);
        fb_write("myos> ");
        fb_set_colour(LIGHT_GREY, BLACK);
        result = readline(line, sizeof(line));
        if (result == -2) {
            fb_write("Error: line too long (maximum 127 characters).\n");
            continue;
        }
        if (result == -3) {
            fb_write("Error: input buffer overflow; please try again.\n");
            continue;
        }
        if (result < 0) {
            fb_write("Error: keyboard input is unavailable.\n");
            continue;
        }
        name = line;
        while (*name == ' ' || *name == '\t')
            name++;
        if (!*name)
            continue;
        args = name;
        while (*args && *args != ' ' && *args != '\t')
            args++;
        if (*args)
            *args++ = 0;
        while (*args == ' ' || *args == '\t')
            args++;
        for (i = 0; i < sizeof(commands) / sizeof(commands[0]); i++) {
            if (equal(name, commands[i].name)) {
                commands[i].function(args);
                break;
            }
        }
        if (i == sizeof(commands) / sizeof(commands[0])) {
            fb_write("Unknown command: ");
            fb_write(name);
            fb_newline();
        }
    }
}
