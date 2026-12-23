// CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons() -- vtable slot 25: forward to the implementation (PImp) when there is one
// Leaf: ?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E7440: the family's slot forwarder, a null-checked tail call through slot 25 (`jmp [eax+0x64]`) of the implementation PImp.Data.
// Name: Ego_r.pdb + FableWin.pdb ?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ, slot 25 of vtable 0x0127094C
//   (engine/CScriptGameResourceObjectScriptedThingBase.h declares it so; the landed 0x00EF8D30 binds this spelling). Was the __fastcall stand-in
//   CScriptGameResourceObjectScriptedThingBase_UnsheatheWeapons(CScriptGameResourceObjectScriptedThingBase*) over an `Inner` vtable view.
// Layout: the shared retail header (FABLE_RETAIL_BASE_OBJECT): PImp CCountedPointer<CScriptGameResourceObjectScriptedThingBase> +0x08 (the recipe of the landed slot rows
//   0x007E7450 IsPerformingScriptTask / 0x007E7480 Wait).
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons()
{
    CScriptGameResourceObjectScriptedThingBase* imp = PImp.Get();
    if (imp)
        imp->UnsheatheWeapons();
}
