// CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks -- vtable slot 11: forward to the implementation (PImp) when there is one
// Leaf: ?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E7370: the family's slot forwarder, a null-checked tail call through slot 11 (`jmp [eax+0x2C]`) of the implementation PImp.Data.
// Name (DEF66, 2026-12-09, PRIORITY beh71): Ego_r.pdb + FableWin.pdb ?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ, slot 11 of vtable 0x0127094C
//   (engine/CScriptGameResourceObjectScriptedThingBase.h declares it so; the script Main rows' vftable emits this spelling). Was ?CScriptGameResourceObjectScriptedThingBase_WaitWhilePerformingTasks@@YIXPAUOuter@@@Z (a __fastcall free function on a raw vtable load) over an `Inner` vtable view on a
//   row-local class model.
// Layout: the shared retail header (FABLE_RETAIL_BASE_OBJECT): PImp CCountedPointer<CScriptGameResourceObjectScriptedThingBase> +0x08 (the recipe of the landed slot rows
//   0x007E72D0 SummonerLightningOrbAttackTarget / 0x007E72F0 MoveToPosition / 0x007E7390 Speak).
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks()
{
    CScriptGameResourceObjectScriptedThingBase* imp = PImp.Get();
    if (imp)
        imp->WaitWhilePerformingTasks();
}
