// CCreatureDef::Alloc() -- the def factory: new CCreatureDef (operator new 0x00BFEA1A, 0xE8 bytes), then a tail jump to the out-of-line default constructor 0x006765A0 when the block is not null
// Leaf: ?Alloc@CCreatureDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0044C08A, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CCreatureDef@@SIPAVCDefClassBase@@XZ;
//   push 0xE8 = sizeof(CCreatureDef) (header assert). Shape: `return new CCreatureDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CCreatureDef::CCreatureDef() 0x006765A0 (??0CCreatureDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: user-declared (FableWin.pdb), user-declared (Ego_r.pdb).
// Branch: FABLE_RETAIL_CCREATUREDEF_TRANSFER (the original PDB members at retail offsets, Codex pass 22); the other branch is the flat opaque model.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCreatureDef.h"

CDefClassBase* FABLE_FASTCALL CCreatureDef::Alloc()
{
    return new CCreatureDef;
}