// CScriptGameResourceObjectScriptedThingBase::ClearAllActions() -- vtable slot 21: forward to the implementation (PImp) when there is one
// Leaf: ?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E7400: the family's slot forwarder, a null-checked tail call through slot 21 (`jmp [eax+0x54]`) of the implementation PImp.Data.
// Name: Ego_r.pdb + FableWin.pdb ?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ, slot 21 of vtable 0x0127094C
//   (engine/CScriptGameResourceObjectScriptedThingBase.h declares it so; the landed 0x00DB09E0 binds this spelling). Was the __fastcall stand-in
//   CScriptGameResourceObjectScriptedThingBase_ClearAllActions(CScriptGameResourceObjectScriptedThingBase*) over an `Inner` vtable view.
// Layout: the shared retail header (FABLE_RETAIL_BASE_OBJECT): PImp CCountedPointer<CScriptGameResourceObjectScriptedThingBase> +0x08 (the recipe of the landed slot rows
//   0x007E7450 IsPerformingScriptTask / 0x007E7480 Wait).
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

void CScriptGameResourceObjectScriptedThingBase::ClearAllActions()
{
    CScriptGameResourceObjectScriptedThingBase* imp = PImp.Get();
    if (imp)
        imp->ClearAllActions();
}
