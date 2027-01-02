#include "entry.h"
; rdi:ImgageBase rsi:ImageSize rdx:FileSystemBase rcx:FileSystemSize !!rbx:StackBase!! r8:StackSize r9:AllocedMemory r10:AllocedMemorySize
; r11:UEFIMemoryMapLength r12:UEFIMemoryMap r13:UEFIRuntimeServices r14:LaunchArgument r15:LaunchArgumentSize rax:descriptionSize
section .text
    global _start
    global setupIDT
    global buildP5Table
    global buildP4Table
_start:
    ; Reset stack
    leaq (%rbx,%r8),%rsp
    pushq $FFFFFFFFFFFFFFFFF
    pushq %rax
    pushq %rbx
    pushq %rcx
    pushq %rdx
    movl $7,%eax
    movl $0,%ecx
    cpuid
    shrq $15,%rcx
    andq $1,%rcx
    movq %rcx,%rax
    popq %rdx
    popq %rcx
    popq %rbx
    ; Push registers
    pushq %rax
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

setupIDT:
    xorq %rax,%rax
    retq
buildP5Table:
    xorq %rbx,%rbx
    movq %rsi,%rcx
loop_2:
    movl (%rcx,%rdx,%rbx),%eax
    cmpq $7,%rax
    je find_success2
    incq %rbx
    cmpq %rbx,%rsi
    je err2
    jmp loop_2
find_success2:
    movq +4(%rcx,%rdx,%rbx),%rax
    movq %cr3,%rbx
    movq %rbx,%r8
    andq $0xFFFFFFFFFFFFF000,%rbx
    andq $0xFFF,%r8
    movq (%rbx),(%rax)
    addq $0xFFFFFFFFFFFFF000,%rax
    orq %r8,%rax
    movq %rax,%cr3
    ;需要初始化一些其他的东西
    andq $0xFFFFFFFFFFFFF000,%rbx
    retq
err2:
    xorq %rax,%rax
    retq
buildP4Table:
    xorq %rbx,%rbx
    movq %rsi,%rcx
loop_1:
    movl (%rcx,%rdx,%rbx),%eax
    cmpq $7,%rax
    je find_success
    incq %rbx
    cmpq %rbx,%rsi
    je err
    jmp loop_1
find_success:
    movq +4(%rcx,%rdx,%rbx),%rax
    movq %cr3,%rbx
    movq %rbx,%r8
    andq $0xFFFFFFFFFFFFF000,%rbx
    andq $0xFFF,%r8
    movq (%rbx),(%rax)
    addq $0xFFFFFFFFFFFFF000,%rax
    orq %r8,%rax
    movq %rax,%cr3
    ;需要初始化一些其他的东西
    andq $0xFFFFFFFFFFFFF000,%rbx
    retq
err:
    xorq %rax,%rax
    retq