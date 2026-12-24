// CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const -- vtable slot 27: forward to the implementation (PImp), false without one
// Leaf: ?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E7460, 15 bytes: mov ecx,[ecx+8] ; test ecx,ecx ; jne ; xor al,al ; ret ;
//   mov eax,[ecx] ; jmp dword ptr [eax+6Ch] (slot 27 of the implementation, a tail call).
// Name: Ego_r.pdb + FableWin.pdb ?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ, slot 27 of vtable 0x0127094C
//   (engine/CScriptGameResourceObjectScriptedThingBase.h declares it so; the landed 0x00E2FF00 binds this spelling). Was the __fastcall stand-in
//   CScriptGameResourceObjectScriptedThingBase_IsFollowingThing(CScriptGameResourceObjectScriptedThingBase*) over an `Inner` vtable view.
// Layout: the shared retail header (FABLE_RETAIL_BASE_OBJECT): PImp CCountedPointer<CScriptGameResourceObjectScriptedThingBase> +0x08 (the recipe of the landed 0x007E7450).
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const
{
    CScriptGameResourceObjectScriptedThingBase* imp = PImp.Get();
    if (imp == 0)
        return false;
    return imp->IsFollowingThing();
}
