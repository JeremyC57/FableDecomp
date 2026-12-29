// CTCInventory::UseQuickAccessExpressionInCutscene(long) -- empty in retail (`ret 4`)
// Leaf: ?UseQuickAccessExpressionInCutscene@CTCInventory@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005819A7, 3 bytes. Caller: CWorld::EAUseQuickAccessItemInCutscene 0x0062AD90.
// Names: Ego_r.pdb / FableWin.pdb (there an empty body too, right in front of UseQuickAccessItem). Include chain of landed 0x005819A1.
// B_SH_VECOVF_POD (2026-12-22): the row leaves the shared stand-in T::Hook for its PDB name on engine/CTCInventory.h. Bytes unchanged.
// Size mode: 0x005819A7 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventory.h"

void CTCInventory::UseQuickAccessExpressionInCutscene(long)
{
}
