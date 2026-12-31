#include "entry.h"

void NORETURN ESCALL entry64(VoidPtr imagineBase,VoidPtr imagineSize,VoidPtr fileSystemBase,Int64 fileSystemSize,VoidPtr stackBase,
    VoidPtr stackSize,VoidPtr memoryBase,VoidPtr memorySize,VoidPtr uefiPageTable,VoidPtr uefiMemoryMap,VoidPtr runtimeService,
    VoidPtr arg,Int64 argLen){
        IDTGate gate[256];
}
void initIDT(VoidPtr idtBase,VoidPtr gdtBase,VoidPtr tssBase,VoidPtr stackBase,VoidPtr stackSize){
    struct IDTGate *gate = (struct IDTGate *)idtBase;
    struct GDTElement_Common *gdt = (struct GDTElement_Common *)gdtBase;
    struct InterruptTSS *tss = (struct InterruptTSS *)tssBase;
    tss->iomap_base=sizeof(struct InterruptTSS);
    tss->ist1=stackBase+stackSize;
    gdt[1].base_low = GDT_COMMON(sizeof(struct InterruptTSS),tss,0x9,0,1,0);
    ((UInt64)gdt[2])|=tss>>32;//gdt[1].base_high = GDT_COMMON(sizeof(struct InterruptTSS),tss,0x9,0,1,0);
    
}