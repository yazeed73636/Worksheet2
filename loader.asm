bits 32
global loader
global sum_result, multiply_result, maximum_result
extern kmain, sum_of_three, multiply, maximum

section .multiboot
align 4
    dd 0x1BADB002
    dd 0
    dd -0x1BADB002

section .rodata
align 8
gdt:
    dq 0
    dq 0x00CF9A000000FFFF
    dq 0x00CF92000000FFFF
gdt_end:
gdt_pointer:
    dw gdt_end - gdt - 1
    dd gdt

section .bss
align 16
kernel_stack resb 16384
stack_top:
sum_result resd 1
multiply_result resd 1
maximum_result resd 1

section .text
loader:
    cli
    cld
    lgdt [gdt_pointer]
    jmp 0x08:.segments
.segments:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, stack_top
    xor ebp, ebp

    ; cdecl arguments are pushed from right to left
    push dword 3
    push dword 2
    push dword 1
    call sum_of_three
    add esp, 12
    mov [sum_result], eax

    push dword 7
    push dword 6
    call multiply
    add esp, 8
    mov [multiply_result], eax

    push dword 9
    push dword 17
    call maximum
    add esp, 8
    mov [maximum_result], eax

    call kmain
.stop:
    cli
    hlt
    jmp .stop

section .note.GNU-stack noalloc noexec nowrite progbits
