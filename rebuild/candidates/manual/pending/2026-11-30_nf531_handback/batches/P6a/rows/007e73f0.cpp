// CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation -- vtable slot 20: forward to the implementation (PImp) when there is one
// Leaf: ?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E73F0: the family's slot forwarder, a null-checked tail call through slot 20 of the implementation PImp.Data (leaf raw-equal).
// Name (NF531, 2026-11-30, PLAN2 P6 E1): Ego_r.pdb + FableWin.pdb ?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z, slot 20 of vtable 0x0127094C
//   (engine/CScriptGameResourceObjectScriptedThingBase.h declares it so; the landed callers bind this spelling). Was ?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@QAEXHHHHHHHHH@Z over an `Inner` vtable view on a
//   row-local class model.
// Layout: the shared retail header (FABLE_RETAIL_BASE_OBJECT): PImp CCountedPointer<CScriptGameResourceObjectScriptedThingBase> +0x08 (the recipe of the landed slot rows
//   0x007E72F0 MoveToPosition / 0x007E7390 Speak / 0x007E7450 IsPerformingScriptTask).
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

void CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation(const CCharString& name, long loops, bool a1, bool a2, bool a3, bool a4, bool a5, bool a6, bool a7)
{
    CScriptGameResourceObjectScriptedThingBase* imp = PImp.Get();
    if (imp)
        imp->PlayLoopingAnimation(name, loops, a1, a2, a3, a4, a5, a6, a7);
}
