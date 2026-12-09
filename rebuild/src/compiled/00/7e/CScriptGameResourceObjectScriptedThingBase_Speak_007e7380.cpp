// CScriptGameResourceObjectScriptedThingBase::Speak -- vtable slot 14: forward to the implementation (PImp) when there is one
// Leaf: ?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E7380: the family's slot forwarder, a null-checked tail call through slot 14 (`jmp [eax+0x38]`) of the implementation PImp.Data.
// Name (DEF66, 2026-12-09, PRIORITY beh71): Ego_r.pdb + FableWin.pdb ?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z, slot 14 of vtable 0x0127094C
//   (engine/CScriptGameResourceObjectScriptedThingBase.h declares it so; the script Main rows' vftable emits this spelling). Was ?Speak@CScriptGameResourceObjectScriptedThingBase@@QAEXHHHHHH@Z over an `Inner` vtable view on a
//   row-local class model.
// Layout: the shared retail header (FABLE_RETAIL_BASE_OBJECT): PImp CCountedPointer<CScriptGameResourceObjectScriptedThingBase> +0x08 (the recipe of the landed slot rows
//   0x007E72D0 SummonerLightningOrbAttackTarget / 0x007E72F0 MoveToPosition / 0x007E7390 Speak).
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing& speaker, unsigned long text_group, ETextGroupSelectionMethod method, bool first_flag, bool second_flag, bool third_flag)
{
    CScriptGameResourceObjectScriptedThingBase* imp = PImp.Get();
    if (imp)
        imp->Speak(speaker, text_group, method, first_flag, second_flag, third_flag);
}
