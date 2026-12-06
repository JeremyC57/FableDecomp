// CThingVillageDef::Alloc() -- the def factory: new CThingVillageDef (operator new 0x00BFEA1A, 0x80 bytes), then a tail jump to the out-of-line default constructor 0x00454F32 when the block is not null
// Leaf: ?Alloc@CThingVillageDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004594CD, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CThingVillageDef@@SIPAVCDefClassBase@@XZ;
//   push 0x80 = sizeof(CThingVillageDef) (retail push; the header asserts no size). Shape: `return new CThingVillageDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CThingVillageDef::CThingVillageDef() 0x00454F32 (??0CThingVillageDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGVILLAGEDEF_ALLOC
#define FABLE_RETAIL_CTHINGVILLAGEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CThingVillageDef.h"

CDefClassBase* FABLE_FASTCALL CThingVillageDef::Alloc()
{
    return new CThingVillageDef;
}