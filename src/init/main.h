#pragma once
#include "include/ESKernelDef.h"

Void _es_KernelInit_UEFI(Void);
Void _es_KernelInit_BIOS(Void);

Void _es_KernelMain(Void);
Void _es_KernelInitMultiThread(Void);
Void _es_KernelIninEnd(Void);