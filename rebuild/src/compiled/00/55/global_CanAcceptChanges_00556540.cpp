// NUISystem::CRedefinerList::CanAcceptChanges() -- false only while the active redefiner list is activated and still has undefined controls
// Leaf: ?CanAcceptChanges@CRedefinerList@NUISystem@@SI_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00556540, 35 bytes, static __fastcall (no arguments), Ego_r + FableWin name sets (public static).
// Port onto engine/NUISystem_CRedefinerList.h: reads the protected static PRedefinerList 0x013B8AC4 (Ego_d, one PDB set), IsActivated +0x17C,
// HaveUndefinedControls +0x184. Was a row-local global over a made-up `Obj* g_obj`.
#define FABLE_RETAIL_CREDEFINERLIST_CANACCEPTCHANGES
#define FABLE_RETAIL_CREDEFINERLIST_PREDEFINERLIST
#include "engine/NUISystem_CRedefinerList.h"

bool __fastcall NUISystem::CRedefinerList::CanAcceptChanges()
{
    if (PRedefinerList && PRedefinerList->IsActivated && PRedefinerList->HaveUndefinedControls)
        return false;
    return true;
}
