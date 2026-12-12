#include "entry.h"
; rdi:ImgageBase rsi:ImageSize rdx:FileSystemBase rcx:FileSystemSize !!rbx:StackBase!! r8:StackSize r9:AllocedMemory r10:AllocedMemorySize
; r11:UEFIPageTable r12:UEFIMemoryMap r13:UEFIRuntimeServices r14:LaunchArgument r15:LaunchArgumentSize
section .text
    global _start

_start:
    ; Reset stack
    leaq (%rbx,%r8),%rax
    movq %rax,%rsp
    andq $-16,%rsp
    subq $8,%rsp
    ; Push registers
    pushq %r15
    pushq %r14
    pushq %r13
    pushq %r12
    pushq %r11
    pushq %r10
    pushq %r9
    movq %r8,%r9
    movq %rbx,%r8
    cld
    callq entry64 ; No return