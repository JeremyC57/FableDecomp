// CObjectFamilyDef::Alloc() -- the def factory: new CObjectFamilyDef (operator new 0x00BFEA1A, 0x48 bytes), then a tail jump to the out-of-line default constructor 0x0045851D when the block is not null
// Leaf: ?Alloc@CObjectFamilyDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00461329, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CObjectFamilyDef@@SIPAVCDefClassBase@@XZ;
//   push 0x48 = sizeof(CObjectFamilyDef) (header assert). Shape: `return new CObjectFamilyDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CObjectFamilyDef::CObjectFamilyDef() 0x0045851D (??0CObjectFamilyDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#define FABLE_RETAIL_COBJECTFAMILYDEF_HP28_DECLS
#define FABLE_RETAIL_COBJECTFAMILYDEF_HP29_DECLS
#define FABLE_RETAIL_COBJECTFAMILYDEF_ALLOC
#define FABLE_RETAIL_COBJECTFAMILYDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CObjectFamilyDef.h"

CDefClassBase* FABLE_FASTCALL CObjectFamilyDef::Alloc()
{
    return new CObjectFamilyDef;
}