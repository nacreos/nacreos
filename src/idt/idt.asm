section .asm

extern int21h_handler
extern irq_master_handler
extern irq_slave_handler

global int21h
global idt_load
global no_interrupt
global irq_master
global irq_slave
global exception_halt
global enable_interrupts
global disable_interrupts

enable_interrupts:
    sti
    ret

disable_interrupts:
    cli
    ret
    
idt_load:

    push ebp
    mov ebp, esp

    ; this is where the fn begins. everything outside is how we make it c compatible
    mov ebx, [ebp+8]
    lidt [ebx]
    ; done

    pop ebp
    ret

int21h:
    pushad
    call int21h_handler
    popad
    iret

no_interrupt:
    iret

irq_master:
    pushad
    call irq_master_handler
    popad
    iret

irq_slave:
    pushad
    call irq_slave_handler
    popad
    iret

exception_halt:
    cli
.halt:
    hlt
    jmp .halt
