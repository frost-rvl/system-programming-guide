; declare interrupt_handler as an extern function
extern interrupt_handler

; Macro for interrupts WITHOUT a cpu-pushed error code
%macro no_error_code_interrupt_handler 1
global interrupt_handler_%1 ; make global interrupt_handler accessible outside this file
interrupt_handler_%1:
    push    dword 0 ; push 0 as error code
    push    dword %1 ; push the vector number
    jmp common_interrupt_handler ; jump to the common handler
%endmacro

; Macro for interrupts WITH a cpu-pushed error code
%macro error_code_interrupt_handler 1
global interrupt_handler_%1 ; make global interrupt_handler accessible outside this file
interrupt_handler_%1:
    push    dword %1 ; push the interrupt number
    jmp common_interrupt_handler ; jump to the common handler
%endmacro

; the common parts of the generic interrupt handler
common_interrupt_handler:
    ;save the registers
    push ebp
    push edi
    push esi
    push edx
    push ecx
    push ebx
    push eax

    ; call the C function
    call interrupt_handler

    ; restore the registers
    pop eax
    pop ebx
    pop ecx
    pop edx
    pop esi
    pop edi
    pop ebp

    ; restore the esp + 8 bytes ( clean up the error code and interrupt number)
    add esp, 8

    ; return to the code that interrupted
    iret

; create handler for interrupts
no_error_code_interrupt_handler 0
no_error_code_interrupt_handler 1
no_error_code_interrupt_handler 2
no_error_code_interrupt_handler 3
no_error_code_interrupt_handler 4
no_error_code_interrupt_handler 5
no_error_code_interrupt_handler 6
no_error_code_interrupt_handler 7

no_error_code_interrupt_handler 32 ; vector 0x20 timer
no_error_code_interrupt_handler 33 ; vector 0x21 keyboard

global idt_load
; idt_load - Loads the interrupt descriptor table (IDT)
; stack: [esp + 4] the address of the first entry in the IDT
;        [esp] the return address

idt_load:
  mov eax, [esp + 4]; load the address of the IDT into register eax
  lidt [eax] ; load the IDT
  ret ; return to the calling function
