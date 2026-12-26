// CTargetingDef::Alloc() -- the def factory: new CTargetingDef (operator new 0x00BFEA1A, 0x90 bytes), then a tail jump to the out-of-line default constructor 0x004538CB when the block is not null
// Leaf: ?Alloc@CTargetingDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004546F5, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CTargetingDef@@SIPAVCDefClassBase@@XZ;
//   push 0x90 = sizeof(CTargetingDef) (header assert). Shape: `return new CTargetingDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CTargetingDef::CTargetingDef() 0x004538CB (??0CTargetingDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTARGETINGDEF_ALLOC
#define FABLE_RETAIL_CTARGETINGDEF_RTTI_DECLS
#define FABLE_RETAIL_CTARGETINGDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CTargetingDef.h"

CDefClassBase* FABLE_FASTCALL CTargetingDef::Alloc()
{
    return new CTargetingDef;
}