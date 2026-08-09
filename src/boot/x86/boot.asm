[org 0x7c00]
jmp BEGIN_BIT16

KERNEL_SIZE db 0

BEGIN_BIT16:
[bits 16]
mov BP,0x0500
mov SP,BP
mov [BOOT_DRIVE],DL
mov BX,0x7e00
mov CL,0x02
mov DH,[KERNEL_SIZE]
add DH,2
mov DL,[BOOT_DRIVE]
;jmp _es_micro_KernelStart