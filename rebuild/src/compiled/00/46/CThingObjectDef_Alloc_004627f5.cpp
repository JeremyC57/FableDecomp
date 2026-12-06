// CThingObjectDef::Alloc() -- the def factory: new CThingObjectDef (operator new 0x00BFEA1A, 0x9C bytes), then a tail jump to the out-of-line default constructor 0x00459102 when the block is not null
// Leaf: ?Alloc@CThingObjectDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004627F5, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CThingObjectDef@@SIPAVCDefClassBase@@XZ;
//   push 0x9C = sizeof(CThingObjectDef) (header assert). Shape: `return new CThingObjectDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CThingObjectDef::CThingObjectDef() 0x00459102 (??0CThingObjectDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGOBJECTDEF_VALIDATE
#include "fable_string.h"
#include "engine/CThingObjectDef.h"

CDefClassBase* FABLE_FASTCALL CThingObjectDef::Alloc()
{
    return new CThingObjectDef;
}