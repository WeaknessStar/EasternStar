#pragma once
#include <include/ESDef.h>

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
    uint32_t reserved0;
    uint64_t rsp0;
    uint64_t rsp1;
    uint64_t rsp2;
    uint64_t reserved1;
    uint64_t ist1;
    uint64_t ist2;
    uint64_t ist3;
    uint64_t ist4;
    uint64_t ist5;
    uint64_t ist6;
    uint64_t ist7;
    uint64_t reserved2;
    uint16_t reserved3;
    uint16_t iomap_base;
}__attribute__((packed));

void ESCALL entry64(VoidPtr imagineBase,VoidPtr imagineSize,VoidPtr fileSystemBase,Int64 fileSystemSize,VoidPtr stackBase,
    VoidPtr stackSize,VoidPtr memoryBase,VoidPtr memorySize,VoidPtr uefiPageTable,VoidPtr uefiMemoryMap,VoidPtr runtimeService,
    VoidPtr arg,Int64 argLen);
void initIDT(VoidPtr idtBase,VoidPtr gdtBase,Int32 gdtSize,VoidPtr tssBase,Int32 tssSize,VoidPtr stackBase,VoidPtr stackSize);