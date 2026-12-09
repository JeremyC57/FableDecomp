// CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion -- vtable slot 15: forward to the implementation (PImp) when there is one
// Leaf: ?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E73A0: the family's slot forwarder, a null-checked tail call through slot 15 (`jmp [eax+0x3C]`) of the implementation PImp.Data.
// Name (DEF66, 2026-12-09, PRIORITY beh71): Ego_r.pdb + FableWin.pdb ?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z, slot 15 of vtable 0x0127094C
//   (engine/CScriptGameResourceObjectScriptedThingBase.h declares it so; the script Main rows' vftable emits this spelling). Was ?AskHeroQuestion@S@@QAEXHHHHHHH@Z over an `Inner` vtable view on a
//   row-local class model.
// Layout: the shared retail header (FABLE_RETAIL_BASE_OBJECT): PImp CCountedPointer<CScriptGameResourceObjectScriptedThingBase> +0x08 (the recipe of the landed slot rows
//   0x007E72D0 SummonerLightningOrbAttackTarget / 0x007E72F0 MoveToPosition / 0x007E7390 Speak).
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

void CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion(const CScriptThing& asker, const char* question, const CCharString& first_answer, const CCharString& second_answer, const CCharString& third_answer, bool first_flag, bool second_flag)
{
    CScriptGameResourceObjectScriptedThingBase* imp = PImp.Get();
    if (imp)
        imp->AskHeroQuestion(asker, question, first_answer, second_answer, third_answer, first_flag, second_flag);
}
