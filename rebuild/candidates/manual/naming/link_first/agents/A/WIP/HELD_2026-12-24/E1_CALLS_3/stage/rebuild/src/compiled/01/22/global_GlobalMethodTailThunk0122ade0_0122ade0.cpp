#include "libpk/PKCCriticalSection.h"
struct AutoTinyThunkTarget
// Leaf: ?GlobalMethodTailThunk_0122ade0@@YIXXZ
{
};
extern AutoTinyThunkTarget g_AutoTinyThunkObject_0143bb14;
void __fastcall GlobalMethodTailThunk_0122ade0()
{
    ((PKCCriticalSection*)&g_AutoTinyThunkObject_0143bb14)->~PKCCriticalSection();
}