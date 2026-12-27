// NUISystem::CFrontEndManager::ProcessEvent(EEvent) -- the override of CObserver's event handler does nothing.
// Leaf: ?ProcessEvent@CFrontEndManager@NUISystem@@UAEXW4EEvent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059B5C2, 3 bytes (`ret 4`); slot 1 of the CFrontEndManager vtable 0x012521A8 (RTTI
//   .?AVCFrontEndManager@NUISystem@@ : CObserver).
// Name: ?ProcessEvent@CFrontEndManager@NUISystem@@UAEXW4EEvent@2@@Z stands in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CFRONTENDMANAGER_DESTRUCTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CFrontEndManager.h"
void NUISystem::CFrontEndManager::ProcessEvent(EEvent)
{
}
