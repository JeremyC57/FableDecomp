// CScriptGameResourceObjectScriptedThingBase::MoveToThing -- vtable slot 5: forward to the implementation (PImp) when there is one
// Leaf: ?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E7300: the family's slot forwarder, a null-checked tail call through slot 5 of the implementation PImp.Data (leaf raw-equal).
// Name (NF531, 2026-11-30, PLAN2 P6 E1): Ego_r.pdb + FableWin.pdb ?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z, slot 5 of vtable 0x0127094C
//   (engine/CScriptGameResourceObjectScriptedThingBase.h declares it so; the landed callers bind this spelling). Was ?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@QAEXHHHHHHH@Z over an `Inner` vtable view on a
//   row-local class model.
// Layout: the shared retail header (FABLE_RETAIL_BASE_OBJECT): PImp CCountedPointer<CScriptGameResourceObjectScriptedThingBase> +0x08 (the recipe of the landed slot rows
//   0x007E72F0 MoveToPosition / 0x007E7390 Speak / 0x007E7450 IsPerformingScriptTask).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing& target, float proximity, EScriptEntityMoveType moveType, bool a1, bool a2, bool a3, bool a4)
{
    CScriptGameResourceObjectScriptedThingBase* imp = PImp.Get();
    if (imp)
        imp->MoveToThing(target, proximity, moveType, a1, a2, a3, a4);
}
