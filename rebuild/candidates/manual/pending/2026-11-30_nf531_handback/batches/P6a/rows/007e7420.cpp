// CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox -- vtable slot 23: forward to the implementation (PImp) when there is one
// Leaf: ?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E7420: the family's slot forwarder, a null-checked tail call through slot 23 of the implementation PImp.Data (leaf raw-equal).
// Name (NF531, 2026-11-30, PLAN2 P6 E1): Ego_r.pdb + FableWin.pdb ?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z, slot 23 of vtable 0x0127094C
//   (engine/CScriptGameResourceObjectScriptedThingBase.h declares it so; the landed callers bind this spelling). Was ?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@QAEXHHH@Z over an `Inner` vtable view on a
//   row-local class model.
// Layout: the shared retail header (FABLE_RETAIL_BASE_OBJECT): PImp CCountedPointer<CScriptGameResourceObjectScriptedThingBase> +0x08 (the recipe of the landed slot rows
//   0x007E72F0 MoveToPosition / 0x007E7390 Speak / 0x007E7450 IsPerformingScriptTask).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(CScriptThing& box, EScriptEntityMoveType moveType, bool flag)
{
    CScriptGameResourceObjectScriptedThingBase* imp = PImp.Get();
    if (imp)
        imp->MoveToAndPickUpGenericBox(box, moveType, flag);
}
