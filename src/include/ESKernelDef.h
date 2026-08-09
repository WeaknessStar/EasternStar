#pragma once
#include "ESDef.h"

#define ESKAPI
/*
* Function Execute State
* If kernel function finished, it must return this type.
*/
typedef ULong ExeState;
#define StateSuccess(x) (x==0)

/*
* Device Object
* Every object,especially hardware device,must have a DeviceObject,if not ,this device is uneffect.
*/