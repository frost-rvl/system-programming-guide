global loader ; the entry symbol for ELF
extern kmain

MAGIC_NUMBER equ 0x1BADB002 ; define the magic number constant
ALIGN_MODULES equ 0x00000001 ; tell GRUB to align modules
; FLAGS equ 0x0 ; multiboot flags
CHECKSUM equ -(MAGIC_NUMBER + ALIGN_MODULES) ; calculate checksum ( magicnumber + checksum + flags should equal 0)
KERNEL_STACK_SIZE equ 4096 ; size of stack in bytes

section .bss
align 4 ; align at 4 bytes
kernel_stack: ; label points to beginning of memory
  resb KERNEL_STACK_SIZE ; reserve stack for the kernel

section .multiboot
align 4 ; the code must be 4 byte aligned
  dd MAGIC_NUMBER ; write the magicnumber to machine code
  dd ALIGN_MODULES
  ; dd FLAGS ; the flags
  dd CHECKSUM ; and the checksum

section .text ; start of the text (code) section
loader: ; label (defined as entry point in linker script)
  ; mov eax, 0xCAFEBABE ; place the number 0xCAFEBABE in the register eax
  mov esp, kernel_stack + KERNEL_STACK_SIZE ; point esp to the start of the stack (end of memory are) 
  push ebx 
  call kmain

.loop:
  jmp .loop ; loop forever
