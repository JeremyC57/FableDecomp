#include "libpk/PKCCriticalSection.h"
struct AutoTinyThunkTarget
// Leaf: ?GlobalMethodTailThunk_0122add0@@YIXXZ
{
};
extern AutoTinyThunkTarget g_AutoTinyThunkObject_0143bafc;
void __fastcall GlobalMethodTailThunk_0122add0()
{
    ((PKCCriticalSection*)&g_AutoTinyThunkObject_0143bafc)->~PKCCriticalSection();
}