#pragma once

#include <include/ESKernelDef.h>
#include <include/ESASMTag.h>

#define DPL_RING0 0
#define DPL_RING3 3
#define IDT_TYPE_INTERRUPT 0xE
#define IDT_TYPE_TRAP 0xF
#define IDT_TYPE_TASK_GATE 0x5
#define IDT_TYPE_CALL_GATE 0xC


struct IDTSpecialBits{
    Int16 ist:3,
           reserved:5,
           type:5,
           dpl:2,
           present:1;
}__attribute__((packed));

#ifdef ES_KERNEL_64BIT
#define IDT_ENTRY(Entry, Selector, IST, Type, DPL, Present) {(Int16)Entry, Selector, {0, IST, Type, DPL, Present}, (Int16)(Entry>>16), (Int32)(Entry>>32), 0}
#else 
#define IDT_ENTRY(Entry, Selector, IST, Type, DPL, Present) {(Int16)Entry, Selector, {0, IST, Type, DPL, Present}, (Int16)(Entry>>16)}
#endif
struct IDTGate {
    Int16 offset_low;
    Int16 selector;
    struct IDTSpecialBits bits;
    Int16 offset_middle;
#ifdef ES_KERNEL_64BIT
    Int32 offset_high;
    Int32 reserved;
#endif
}__attribute__((packed));

static struct IDTGate idt[256]={
    IDT_ENTRY(0, 0, 0, IDT_TYPE_INTERRUPT, DPL_RING0, 0),
};

void IDTInit(void);