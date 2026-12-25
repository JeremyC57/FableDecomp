// NUISystem::CFrontEndList::ProcessEvent(EEvent) -- the override of CObserver's event handler does nothing.
// Leaf: ?ProcessEvent@CFrontEndList@NUISystem@@UAEXW4EEvent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054C420, 3 bytes (`ret 4`); slot 1 of CFrontEndList's CObserver vtable 0x012491FC (RTTI
//   .?AVCFrontEndList@NUISystem@@).
// Name: ?ProcessEvent@CFrontEndList@NUISystem@@UAEXW4EEvent@2@@Z stands in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CLISTSTATE_STRUCT
#include "engine/NUISystem_CFrontEndList.h"
void NUISystem::CFrontEndList::ProcessEvent(EEvent)
{
}
