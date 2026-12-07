// NUISystem::CRedefinerList::IsRedefinerListActive() -- whether there is an active redefiner list and it is activated
// Leaf: ?IsRedefinerListActive@CRedefinerList@NUISystem@@SI_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00556520, 19 bytes, static __fastcall (no arguments), Ego_r + FableWin name sets (public static).
// Port onto engine/NUISystem_CRedefinerList.h: reads the protected static PRedefinerList 0x013B8AC4 (Ego_d, one PDB set) and IsActivated +0x17C.
// Was the row-local global `char IsRedefinerListActive()` over a made-up `RedefinerMgr* g_redefinerMgr`.
#define FABLE_RETAIL_CREDEFINERLIST_PREDEFINERLIST
#include "engine/NUISystem_CRedefinerList.h"

bool __fastcall NUISystem::CRedefinerList::IsRedefinerListActive()
{
    if (PRedefinerList)
        return PRedefinerList->IsActivated;
    return false;
}
