global gdt_flush ; make the label setgdt available outside of this file 

%define KERNEL_CS 0x08
%define KERNEL_DS 0x10

gdt_flush:
  mov eax, [esp + 4]
  lgdt [eax]

  mov ax, KERNEL_DS ; kernel data selector
  mov ds, ax
  mov es, ax
  mov fs, ax
  mov gs, ax
  mov ss, ax

  jmp KERNEL_CS:.flush_cs ;far jump reloads cs with kernel code selector

.flush_cs: 
  ret
