# Worksheet 2

This project contains both parts of Worksheet 2. It starts with a small
32-bit kernel, adds C functions and a framebuffer driver, then adds keyboard
interrupts, buffered input and a command terminal.

The earlier tasks have separate demo kernels. The default kernel combines
the framebuffer, keyboard and terminal in one OS.

## Project files

| Location | Contents |
| --- | --- |
| `source/` | Boot code, linker script, C functions, demo kernels and terminal |
| `drivers/` | Port I/O declarations, framebuffer, IDT, PIC, keyboard and input buffer |
| `iso/boot/grub/menu.lst` | GRUB menu that loads `/boot/kernel.elf` |
| `Makefile` | Assembly, compilation, linking, ISO creation and QEMU targets |
| `screenshots/` | Results captured from QEMU |

The build uses NASM, GCC, GNU ld, genisoimage and QEMU. It targets a BIOS PC
with 32-bit x86 protected mode and an 80 by 25 VGA text display. It does not
link against the host C library.

GRUB Legacy's `stage2_eltorito` is a build dependency. The Makefile copies
`/opt/os/stage2_eltorito` when available. Otherwise, it downloads the bootloader
from the URL configured in the Makefile and verifies its SHA-256 checksum.
The downloaded bootloader and generated build files are excluded by `.gitignore`.

| Target | Result |
| --- | --- |
| `make` | Builds the final `os.iso` |
| `make demos` | Builds all five demo ISOs |
| `make run-task1` | Boots the register-marker demo with a QEMU monitor and CPU log |
| `make run-task2` | Shows the three C function results |
| `make run-part1` | Shows the framebuffer tests |
| `make run-keyboard` | Runs the keyboard display demo |
| `make run` | Runs the final command terminal |
| `make run-curses` | Runs `os.iso` in a text terminal |
| `make run-curses IMAGE=part1.iso` | Runs the framebuffer demo in a text terminal |
| `make clean` | Removes generated objects, kernels, ISOs and logs |

## Part 1, Task 1: booting the kernel

`source/loader_task1.asm` contains a Multiboot header and the first kernel.
The header has the magic value `0x1BADB002`, flags of zero and a checksum
that makes the three header words add to zero.

`source/link.ld` starts the kernel at `0x00100000` and places the Multiboot
header first. NASM produces an ELF32 object, ld links it, and genisoimage
creates a bootable ISO containing GRUB and the kernel.

The entry point writes the required marker and stops:

```asm
loader:
    cli
    mov eax, 0xCAFEBABE
    jmp .stop
.stop:
    hlt
    jmp .stop
```

The jump separates the write from the stopping block, so the CPU trace also
records the new value. Interrupts stay disabled and `hlt` avoids a busy loop.
QEMU's `info registers` showed `EAX=cafebabe`. The CPU log contained the
same marker. CPU tracing is limited to the kernel address range
`0x100000..0x10ffff`, avoiding a large log of BIOS startup instructions.

![Task 1: EAX marker in the QEMU monitor](screenshots/01_boot_registers.png)

## Part 1, Task 2: calling C from assembly

`source/loader.asm` sets up a flat GDT, reloads the segment registers and
sets ESP to the top of a 16 KiB stack. Code uses selector `0x08` and data
uses selector `0x10`. These are also the selectors used by the interrupt code.

The loader calls three functions from `source/functions.c`. With cdecl,
arguments are pushed from right to left, the caller removes them afterwards,
and EAX holds the return value. For example:

```asm
push dword 3
push dword 2
push dword 1
call sum_of_three
add esp, 12
mov [sum_result], eax
```

The three results are saved before calling `kmain`. The Task 2 demo prints:

| Function call | Result |
| --- | ---: |
| `sum_of_three(1, 2, 3)` | 6 |
| `multiply(6, 7)` | 42 |
| `maximum(17, 9)` | 17 |

![Three C functions called from assembly](screenshots/02_c_functions.png)

## Part 1, Task 3: framebuffer driver

`drivers/frame_buffer.c` writes to VGA text memory at `0xB8000`. Each screen
cell uses two bytes: a character and a colour attribute. The cell index is
`y * 80 + x`. The foreground uses the low four attribute bits, and the
background uses the high four bits.

```c
screen[cursor_y * FB_WIDTH + cursor_x] =
    ((u16int)colour << 8) | (u8int)c;
```

The driver provides these operations:

| Function | Purpose |
| --- | --- |
| `fb_clear()` | Fill the display with spaces and move the cursor to `(0, 0)` |
| `fb_set_colour(fg, bg)` | Set foreground and background colours |
| `fb_move(x, y)` | Move the cursor, returning `-1` for an invalid coordinate |
| `fb_write_char(c)` | Display a character and advance the cursor |
| `fb_write(text)` | Display a null-terminated string |
| `fb_write_number(value)` | Display a signed decimal integer |
| `fb_newline()` | Move to the next line |
| `fb_backspace()` | Move backwards and erase the previous character |

The hardware cursor is updated through ports `0x3D4` and `0x3D5`. Lines wrap
at column 80. At the bottom of the screen, existing rows move up and the last
row is cleared. Number printing handles zero, negative values and the minimum
signed 32-bit integer without negating it as a signed value.

`source/kmain_framebuffer.c` tests clearing, colours, positioning at `(10, 10)`,
strings, integer limits and rejected coordinates `(80, 0)` and `(0, 25)`.

![Framebuffer API results](screenshots/03_framebuffer.png)

## Part 1, Task 4: documentation

This README explains the boot process, assembly-to-C calls, framebuffer API
and the input and terminal code. The screenshots show the results, and the
short snippets refer to the source files rather than repeating whole files.

## Part 2, Task 1: keyboard interrupts

`source/io.asm` provides `inb` and `outb`. The keyboard handler reads status
from port `0x64` and scan codes from port `0x60`.

`drivers/interrupts.c` installs a 256-entry IDT. Each gate has selector `0x08`
and attributes `0x8E`. The IDT limit is `sizeof(idt) - 1`.
`drivers/interrupt_asm.asm` supplies the entry stubs. They save registers,
provide a consistent interrupt number/error-code layout, call the C handler,
restore the saved state and return with `iretd`.

The PIC is remapped to vectors `0x20` and `0x28`, so IRQ1 uses vector `0x21`.
Only the keyboard IRQ is unmasked. After handling it, the PIC receives an
end-of-interrupt acknowledgement. Interrupts are enabled after setup.

`drivers/keyboard.c` translates set-1 US scan codes. It supports letters,
digits, common punctuation, space, Enter, Backspace, both Shift keys and
Caps Lock. Key releases update modifier state but do not print characters.
Extended keys are ignored.

The keyboard demo enables interrupt-time echo. Ordinary keys print to the
screen, Enter starts a new line, and Backspace removes a typed character.
Backspace does not erase the introductory text when the current line is empty.

![Keyboard display with editing and shifted characters](screenshots/04_keyboard.png)

## Part 2, Task 2: buffered input

`drivers/input.c` uses a 256-byte circular buffer. One slot stays empty to
distinguish a full buffer from an empty one, so it can store 255 characters.
The interrupt handler adds characters at `head`; `getc()` removes them at
`tail`. The indices wrap around at the end of the array.

```c
u32int next = (head + 1) % INPUT_SIZE;
if (next == tail) {
    dropped++;
    return 0;
}
input_buffer[head] = c;
head = next;
```

When full, the newest character is dropped and a counter is incremented.
`getc()` temporarily disables interrupts while checking and updating the
consumer state. If the buffer is empty, adjacent `sti` and `hlt` instructions
allow it to sleep without missing the keyboard wakeup. If called with
interrupts already disabled and no input available, it returns `-1`.

`readline(buffer, size)` reads until Enter, echoes accepted characters,
supports Backspace and always terminates a valid destination with a null byte.
It reserves space for that byte. An overlong line is consumed through Enter
and rejected, so its remaining characters do not become another command.
Backspace can remove excess characters before the line is submitted.

| Return value | Meaning |
| --- | --- |
| Zero or greater | Number of characters stored |
| `-1` | Invalid destination or input unavailable |
| `-2` | Line exceeds the destination capacity |
| `-3` | Characters were lost because the circular buffer filled |

The terminal disables interrupt-time echo. Characters are queued by the IRQ
handler and echoed once by `readline()`, which also protects the prompt from
Backspace. If input was lost, the terminal rejects that line instead of
executing an incomplete command.

![Long input rejected and the next command accepted](screenshots/07_input_limits.png)

## Part 2, Task 3: command terminal

`source/kmain.c` initializes the display and keyboard, then calls
`terminal_run()`. The terminal displays `myos> ` and reads into a 128-byte
array, allowing commands of up to 127 characters.

`source/terminal.c` separates the command name from its arguments. Leading
spaces and empty lines are accepted. A small table maps each name to a
function:

```c
static const struct command commands[] = {
    {"help", command_help},
    {"echo", command_echo},
    {"clear", command_clear},
    {"version", command_version}
};
```

| Command | Behaviour |
| --- | --- |
| `help` | Lists the four available commands |
| `echo hello world` | Prints `hello world` |
| `clear` | Clears the display and shows a new prompt |
| `version` | Prints `Tiny OS 1.0 (32-bit x86)` |

An unknown name prints `Unknown command:` followed by the name, and the
terminal returns to the prompt. Backspace edits the line before parsing.

![Terminal commands and unknown input](screenshots/05_terminal.png)

![Display after the clear command](screenshots/06_clear.png)

## Results

The initial verification used QEMU 10.0.13. The kernels were also built and
run in Ubuntu on Windows through WSL. The seven screenshots show those WSL
runs: the register marker, C functions, framebuffer, keyboard editing,
terminal commands, clearing and input limits. All screenshots show actual
QEMU output.

Twenty verification groups passed, with no failed groups. Buffer and scan-code
checks also used a host-side C harness with more than 2,500 assertions.

| Area | Observed result |
| --- | --- |
| ISO boot | EAX was `cafebabe` in the monitor and CPU trace |
| Assembly/C calls | Returned 6, 42 and 17 |
| Framebuffer | Correct text, colour attributes, positioning and cleared rows |
| Integer output | Correct zero, negative and signed 32-bit limits |
| Keyboard | Ordinary keys, Shift, Enter and Backspace worked |
| Circular buffer | FIFO order, wraparound, full-buffer handling and recovery passed |
| Line input | Bounds, null termination, editing and overflow checks passed |
| Commands | Help, echo, clear, version, unknown and empty input worked |
| Scrolling | Latest output stayed visible after more than 25 lines |
| Long command | 140-character input was rejected; the next command worked |

The implementation uses a US keyboard map. Command history, tab completion,
filesystem commands and user processes are outside the implemented tasks.
