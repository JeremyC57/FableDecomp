// CScriptGameResourceObjectScriptedThingBase::FollowThing -- vtable slot 7: forward to the implementation (PImp) when there is one
// Leaf: ?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E7320: the family's slot forwarder, a null-checked tail call through slot 7 of the implementation PImp.Data (leaf raw-equal).
// Name (NF531, 2026-11-30, PLAN2 P6 E1): Ego_r.pdb + FableWin.pdb ?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z, slot 7 of vtable 0x0127094C
//   (engine/CScriptGameResourceObjectScriptedThingBase.h declares it so; the landed callers bind this spelling). Was ?FollowThing@CScriptGameResourceObjectScriptedThingBase@@QAEXHHH@Z over an `Inner` vtable view on a
//   row-local class model.
// Layout: the shared retail header (FABLE_RETAIL_BASE_OBJECT): PImp CCountedPointer<CScriptGameResourceObjectScriptedThingBase> +0x08 (the recipe of the landed slot rows
//   0x007E72F0 MoveToPosition / 0x007E7390 Speak / 0x007E7450 IsPerformingScriptTask).
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

void CScriptGameResourceObjectScriptedThingBase::FollowThing(const CScriptThing& target, float distance, bool flag)
{
    CScriptGameResourceObjectScriptedThingBase* imp = PImp.Get();
    if (imp)
        imp->FollowThing(target, distance, flag);
}
