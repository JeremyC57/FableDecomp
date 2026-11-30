// CScriptGameResourceObjectScriptedThingBase::StopFollowingThing -- vtable slot 8: forward to the implementation (PImp) when there is one
// Leaf: ?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E7330: the family's slot forwarder, a null-checked tail call through slot 8 of the implementation PImp.Data (leaf raw-equal).
// Name (NF531, 2026-11-30, PLAN2 P6 E1): Ego_r.pdb + FableWin.pdb ?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z, slot 8 of vtable 0x0127094C
//   (engine/CScriptGameResourceObjectScriptedThingBase.h declares it so; the landed callers bind this spelling). Was ?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@QAEXH@Z over an `Inner` vtable view on a
//   row-local class model.
// Layout: the shared retail header (FABLE_RETAIL_BASE_OBJECT): PImp CCountedPointer<CScriptGameResourceObjectScriptedThingBase> +0x08 (the recipe of the landed slot rows
//   0x007E72F0 MoveToPosition / 0x007E7390 Speak / 0x007E7450 IsPerformingScriptTask).
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing& target)
{
    CScriptGameResourceObjectScriptedThingBase* imp = PImp.Get();
    if (imp)
        imp->StopFollowingThing(target);
}
