bits 32
extern interrupt_handler
global load_idt, interrupt_stub_table

section .text
load_idt:
    mov eax, [esp + 4]
    lidt [eax]
    ret

%macro interrupt_stub 1
interrupt_handler_%1:
%if %1 != 8 && %1 != 10 && %1 != 11 && %1 != 12 && %1 != 13 && %1 != 14 && %1 != 17 && %1 != 21 && %1 != 29 && %1 != 30
    push dword 0
%endif
    push dword %1
    jmp common_interrupt_handler
%endmacro

%assign vector 0
%rep 256
    interrupt_stub vector
%assign vector vector + 1
%endrep

common_interrupt_handler:
    cld
    pushad
    push ds
    push es
    push fs
    push gs
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    push esp
    call interrupt_handler
    add esp, 4
    pop gs
    pop fs
    pop es
    pop ds
    popad
    add esp, 8
    iretd

section .rodata
align 4
interrupt_stub_table:
%assign vector 0
%rep 256
    dd interrupt_handler_%+vector
%assign vector vector + 1
%endrep

section .note.GNU-stack noalloc noexec nowrite progbits
