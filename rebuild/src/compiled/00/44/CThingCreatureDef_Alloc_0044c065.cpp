// CThingCreatureDef::Alloc() -- the def factory: new CThingCreatureDef (operator new 0x00BFEA1A, 0x14C bytes), then a tail jump to the out-of-line default constructor 0x00670F70 when the block is not null
// Leaf: ?Alloc@CThingCreatureDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0044C065, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CThingCreatureDef@@SIPAVCDefClassBase@@XZ;
//   push 0x14C = sizeof(CThingCreatureDef) (header assert). Shape: `return new CThingCreatureDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CThingCreatureDef::CThingCreatureDef() 0x00670F70 (??0CThingCreatureDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: user-declared (FableWin.pdb), user-declared (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGCREATUREDEF_ALLOC
#define FABLE_RETAIL_CTHINGCREATUREDEF_RTTI_DECLS
#define FABLE_RETAIL_CTHINGCREATUREDEF_TRANSFER_PASS24
#define FABLE_RETAIL_CTHINGCREATUREDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CThingCreatureDef.h"

CDefClassBase* FABLE_FASTCALL CThingCreatureDef::Alloc()
{
    return new CThingCreatureDef;
}