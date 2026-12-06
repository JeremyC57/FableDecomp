// COpinionDeedEffectsDef::Alloc() -- the def factory: new COpinionDeedEffectsDef (operator new 0x00BFEA1A, 0x80 bytes), then a tail jump to the out-of-line default constructor 0x00456D69 when the block is not null
// Leaf: ?Alloc@COpinionDeedEffectsDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045E53C, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@COpinionDeedEffectsDef@@SIPAVCDefClassBase@@XZ;
//   push 0x80 = sizeof(COpinionDeedEffectsDef) (retail push; the header asserts no size). Shape: `return new COpinionDeedEffectsDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; COpinionDeedEffectsDef::COpinionDeedEffectsDef() 0x00456D69 (??0COpinionDeedEffectsDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/COpinionDeedEffectsDef.h"

CDefClassBase* FABLE_FASTCALL COpinionDeedEffectsDef::Alloc()
{
    return new COpinionDeedEffectsDef;
}