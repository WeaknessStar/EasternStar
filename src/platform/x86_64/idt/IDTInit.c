#include "IDTInit.h"

void IDTInit(void){
    __asm__ volatile("push $idt");
    __asm__ volatile("lidt (%rsp)");
}