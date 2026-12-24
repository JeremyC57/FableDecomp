#include "engine/CSymbolMap.h"
struct AutoTinyThunkTarget
// Leaf: ?GlobalMethodTailThunk_01229b20@@YIXXZ
{
};
extern AutoTinyThunkTarget g_AutoTinyThunkObject_013badb4;
void __fastcall GlobalMethodTailThunk_01229b20()
{
    ((CSymbolMap*)&g_AutoTinyThunkObject_013badb4)->CSymbolMap::~CSymbolMap();
}