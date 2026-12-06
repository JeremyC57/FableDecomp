// NUISystem::CUILocaleGraphicsDef::Alloc() -- the def factory: new CUILocaleGraphicsDef (operator new 0x00BFEA1A, 0x58 bytes), then a tail jump to the out-of-line default constructor 0x0045A0EE when the block is not null
// Leaf: ?Alloc@CUILocaleGraphicsDef@NUISystem@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00463109, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CUILocaleGraphicsDef@NUISystem@@SIPAVCDefClassBase@@XZ;
//   push 0x58 = sizeof(CUILocaleGraphicsDef) (retail push; the header asserts no size). Shape: `return new CUILocaleGraphicsDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CUILocaleGraphicsDef::CUILocaleGraphicsDef() 0x0045A0EE (??0CUILocaleGraphicsDef@NUISystem@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/NUISystem_CUILocaleGraphicsDef.h"

CDefClassBase* FABLE_FASTCALL NUISystem::CUILocaleGraphicsDef::Alloc()
{
    return new NUISystem::CUILocaleGraphicsDef;
}