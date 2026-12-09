// CScriptGameResourceObjectScriptedThingBase::Converse -- vtable slot 16: forward to the implementation (PImp) when there is one
// Leaf: ?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E73B0: the family's slot forwarder, a null-checked tail call through slot 16 (`jmp [eax+0x40]`) of the implementation PImp.Data.
// Name (DEF66, 2026-12-09, PRIORITY beh71): Ego_r.pdb + FableWin.pdb ?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z, slot 16 of vtable 0x0127094C
//   (engine/CScriptGameResourceObjectScriptedThingBase.h declares it so; the script Main rows' vftable emits this spelling). Was ?Converse@S@@QAEXHH@Z over an `Inner` vtable view on a
//   row-local class model.
// Layout: the shared retail header (FABLE_RETAIL_BASE_OBJECT): PImp CCountedPointer<CScriptGameResourceObjectScriptedThingBase> +0x08 (the recipe of the landed slot rows
//   0x007E72D0 SummonerLightningOrbAttackTarget / 0x007E72F0 MoveToPosition / 0x007E7390 Speak).
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

void CScriptGameResourceObjectScriptedThingBase::Converse(const CScriptGameResourceObjectScriptedThingBase& other, const char* text)
{
    CScriptGameResourceObjectScriptedThingBase* imp = PImp.Get();
    if (imp)
        imp->Converse(other, text);
}
