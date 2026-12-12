#include "entry.h"

void NORETURN ESCALL entry64(VoidPtr imagineBase,VoidPtr imagineSize,VoidPtr fileSystemBase,Int64 fileSystemSize,VoidPtr stackBase,
    VoidPtr stackSize,VoidPtr memoryBase,VoidPtr memorySize,VoidPtr uefiPageTable,VoidPtr uefiMemoryMap,VoidPtr runtimeService,
    VoidPtr arg,Int64 argLen){
        IDTGate gate[256];
        gate[0].ist=0;
}