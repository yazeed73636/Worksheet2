bits 32
global loader

section .multiboot
align 4
    dd 0x1BADB002
    dd 0
    dd -0x1BADB002

section .text
loader:
    cli
    mov eax, 0xCAFEBABE
    jmp .stop
.stop:
    hlt
    jmp .stop

section .note.GNU-stack noalloc noexec nowrite progbits
