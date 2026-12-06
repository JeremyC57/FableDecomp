// CThingHolySiteDef::Alloc() -- the def factory: new CThingHolySiteDef (operator new 0x00BFEA1A, 0x80 bytes), then a tail jump to the out-of-line default constructor 0x00454D9E when the block is not null
// Leaf: ?Alloc@CThingHolySiteDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00459423, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CThingHolySiteDef@@SIPAVCDefClassBase@@XZ;
//   push 0x80 = sizeof(CThingHolySiteDef) (header assert). Shape: `return new CThingHolySiteDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CThingHolySiteDef::CThingHolySiteDef() 0x00454D9E (??0CThingHolySiteDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGHOLYSITEDEF_ALLOC
#define FABLE_RETAIL_CTHINGHOLYSITEDEF_RTTI_DECLS
#define FABLE_RETAIL_CTHINGHOLYSITEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CThingHolySiteDef.h"

CDefClassBase* FABLE_FASTCALL CThingHolySiteDef::Alloc()
{
    return new CThingHolySiteDef;
}