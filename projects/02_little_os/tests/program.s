BITS 32
; example of program to run in kernel mode
; set eax and edx to some distinguishable number, to read from the log afterwards
mov eax, 0xDEADBEEF
mov edx, eax

; enter infinite loop, nothing more to do
; $ means "beginning of line", ie. the same instruction
.halt:
  jmp .halt

