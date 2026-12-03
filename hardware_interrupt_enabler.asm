bits 32
global enable_hardware_interrupts, disable_hardware_interrupts
global interrupts_save_and_disable, interrupts_restore, wait_for_interrupt

section .text
enable_hardware_interrupts:
    sti
    ret

disable_hardware_interrupts:
    cli
    ret

interrupts_save_and_disable:
    pushfd
    pop eax
    cli
    ret

interrupts_restore:
    push dword [esp + 4]
    popfd
    ret

wait_for_interrupt:
    sti
    hlt
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
