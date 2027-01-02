#pragma once
#include <basic/ESDef.h>

#ifdef __GNUC__
#define GDT_COMMON(Limit, Base, Type, DPL, Present,Granularity) {(UInt16)Limit, (UInt16)Base, ((Base>>16)&0xFF), Type,DPL<<1,Present,Base>>24&0xFF,0 ,Granularity,((Base>>24)&0xFF)}
#define IDT_ENTRY(Entry, Selector, IST, Type, DPL, Present) {(UInt16)Entry, Selector, IST, 0, Type, DPL, Present, (UInt16)(Entry>>16), (UInt32)(Entry>>32), 0}
#else
#define GDT_COMMON(Limit, Base, Type, DPL, Present,Granularity) {(UInt16)Limit, (UInt16)Base, ((Base>>16)&0xFF), (Type<<3)|(DPL<<1)|(Present),(Limit>>16&0xF)|(), ((Base>>24)&0xFF)}
#define IDT_ENTRY(Entry, Selector, IST, Type, DPL, Present) {(UInt16)Entry, Selector, ((IST<<13)|(Type<<3)|(DPL<<1)|(Present)), (UInt16)(Entry>>16), (UInt32)(Entry>>32), 0}
#endif
#define DPL_RING0 0
#define DPL_RING3 3
#define IDT_TYPE_INTERRUPT 0xE
#define IDT_TYPE_TRAP 0xF
#define IDT_TYPE_TASK_GATE 0x5
#define IDT_TYPE_CALL_GATE 0xC

struct IDTGate {
    UInt16 offset_low;
    UInt16 selector;
#ifdef __GNUC__
    unsigned ist:3,reserved_1:5,type:5,dpl:2,present:1;
#else
    UInt16 types;
#endif
    UInt16 offset_middle;
    UInt32 offset_high;
    UInt32 reserved_2;
}__attribute__((packed));

struct GDTElement_Common{
    UInt16 limit0;
    UInt16 base_low;
    UInt8 base_middle;
#ifdef __GNUC__
    unsigned type:5,dpl:2,present:1;
    unsigned limit1:4,reserved_1:3,granularity:1;
#else
    UInt8 types;
    UInt8 attr;
#endif
    UInt8 base_high;
}__attribute__((packed));
struct GDTElement_TSS{
    UInt16 limit0;
    UInt16 base_low;
    UInt8 base_middle;
#ifdef __GNUC__
    unsigned type:5,dpl:2,present:1;
    unsigned limit1:4,reserved_1:3,granularity:1;
#else
    UInt8 types;
    UInt8 attr;
#endif
    UInt8 base_high;
    UInt32 base_64extra;
    UInt32 reserved_2;
}__attribute__((packed));

typedef struct InterruptTSS{
    Int32 reserved0;
    Int64 rsp0;
    Int64 rsp1;
    Int64 rsp2;
    Int64 reserved1;
    Int64 ist1;
    Int64 ist2;
    Int64 ist3;
    Int64 ist4;
    Int64 ist5;
    Int64 ist6;
    Int64 ist7;
    Int64 reserved2;
    Int16 reserved3;
    Int16 iomap_base;
}__attribute__((packed));

void ESCALL entry64(VoidPtr imagineBase,VoidPtr imagineSize,VoidPtr fileSystemBase,Int64 fileSystemSize,VoidPtr stackBase,
    VoidPtr stackSize,VoidPtr memoryBase,VoidPtr memorySize,VoidPtr uefiMemoryMapLength,VoidPtr uefiMemoryMap,VoidPtr runtimeService,
    VoidPtr arg,Int64 argLen,Bool isP5Level,Int64 uefiMemoryMapDescriptorSize);
void initIDT(VoidPtr idtBase,VoidPtr gdtBase,Int32 gdtSize,VoidPtr tssBase,Int32 tssSize,VoidPtr stackBase,VoidPtr stackSize);
VoidPtr buildP5Table(VoidPtr UEFIMemoryMap,Int64 UEFIMemoryMapLength,Int64 UEFIMemoryMapDescriptorSize);
VoidPtr buildP4Table(VoidPtr UEFIMemoryMap,Int64 UEFIMemoryMapLength,Int64 UEFIMemoryMapDescriptorSize);