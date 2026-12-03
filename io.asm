bits 32
global outb, inb

section .text
outb:
    mov dx, [esp + 4]
    mov al, [esp + 8]
    out dx, al
    ret

inb:
    mov dx, [esp + 4]
    xor eax, eax
    in al, dx
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
