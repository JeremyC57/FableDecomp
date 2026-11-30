// CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning -- vtable slot 9: forward to the implementation (PImp) when there is one; false without one
// Leaf: ?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E7340: the family's slot forwarder, a null-checked tail call through slot 9 of the implementation PImp.Data (leaf raw-equal).
// Name (NF531, 2026-11-30, PLAN2 P6 E1): Ego_r.pdb + FableWin.pdb ?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z, slot 9 of vtable 0x0127094C
//   (engine/CScriptGameResourceObjectScriptedThingBase.h declares it so; the landed callers bind this spelling). Was ?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@QAEDH@Z over an `Inner` vtable view on a
//   row-local class model.
// Layout: the shared retail header (FABLE_RETAIL_BASE_OBJECT): PImp CCountedPointer<CScriptGameResourceObjectScriptedThingBase> +0x08 (the recipe of the landed slot rows
//   0x007E72F0 MoveToPosition / 0x007E7390 Speak / 0x007E7450 IsPerformingScriptTask).
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing& target) const
{
    CScriptGameResourceObjectScriptedThingBase* imp = PImp.Get();
    if (imp == 0)
        return false;
    return imp->IsFollowActionRunning(target);
}
