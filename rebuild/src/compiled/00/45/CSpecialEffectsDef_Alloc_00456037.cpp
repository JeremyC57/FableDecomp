// CSpecialEffectsDef::Alloc() -- the def factory: new CSpecialEffectsDef (operator new 0x00BFEA1A, 0x34 bytes), then a tail jump to the out-of-line default constructor 0x00454629 when the block is not null
// Leaf: ?Alloc@CSpecialEffectsDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00456037, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSpecialEffectsDef@@SIPAVCDefClassBase@@XZ;
//   push 0x34 = sizeof(CSpecialEffectsDef) (header assert). Shape: `return new CSpecialEffectsDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialEffectsDef::CSpecialEffectsDef() 0x00454629 (??0CSpecialEffectsDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SKYBEAM_ORIGINAL
#include "engine/CSpecialEffectsDef.h"

CDefClassBase* FABLE_FASTCALL CSpecialEffectsDef::Alloc()
{
    return new CSpecialEffectsDef;
}