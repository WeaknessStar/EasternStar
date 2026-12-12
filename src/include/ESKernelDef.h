#pragma once
#include "ESDef.h"

#define ESKAPI
/*
* Function Execute State
* If kernel function finished, it must return this type.
*/
typedef ULong ExeState;
#define StateSuccess(x) (x==0)

#define ExecuteSuccess 0
#define ExecuteFailed -1