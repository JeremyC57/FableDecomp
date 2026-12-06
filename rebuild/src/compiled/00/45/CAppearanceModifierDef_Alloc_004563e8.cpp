// CAppearanceModifierDef::Alloc() -- the def factory: new CAppearanceModifierDef (operator new 0x00BFEA1A, 0x70 bytes), then a tail jump to the out-of-line default constructor 0x004546AF when the block is not null
// Leaf: ?Alloc@CAppearanceModifierDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004563E8, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAppearanceModifierDef@@SIPAVCDefClassBase@@XZ;
//   push 0x70 = sizeof(CAppearanceModifierDef) (header assert). Shape: `return new CAppearanceModifierDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CAppearanceModifierDef::CAppearanceModifierDef() 0x004546AF (??0CAppearanceModifierDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_ALLOC
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CAppearanceModifierDef.h"

CDefClassBase* FABLE_FASTCALL CAppearanceModifierDef::Alloc()
{
    return new CAppearanceModifierDef;
}