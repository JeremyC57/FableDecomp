// CScriptGameResourceObjectScriptedThingBase::Wait -- vtable slot 29: forward to the implementation (PImp) when there is one
// Leaf: ?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E7480: the family's slot forwarder, a null-checked tail call through slot 29 (`jmp [eax+0x74]`) of the implementation PImp.Data.
// Name (DEF66, 2026-12-09, PRIORITY beh71): Ego_r.pdb + FableWin.pdb ?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z, slot 29 of vtable 0x0127094C
//   (engine/CScriptGameResourceObjectScriptedThingBase.h declares it so; the script Main rows' vftable emits this spelling). Was ?Wait@S@@QAEXH@Z over an `Inner` vtable view on a
//   row-local class model.
// Layout: the shared retail header (FABLE_RETAIL_BASE_OBJECT): PImp CCountedPointer<CScriptGameResourceObjectScriptedThingBase> +0x08 (the recipe of the landed slot rows
//   0x007E72D0 SummonerLightningOrbAttackTarget / 0x007E72F0 MoveToPosition / 0x007E7390 Speak).
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

void CScriptGameResourceObjectScriptedThingBase::Wait(float seconds)
{
    CScriptGameResourceObjectScriptedThingBase* imp = PImp.Get();
    if (imp)
        imp->Wait(seconds);
}
