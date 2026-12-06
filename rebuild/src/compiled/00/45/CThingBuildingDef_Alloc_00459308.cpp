// CThingBuildingDef::Alloc() -- the def factory: new CThingBuildingDef (operator new 0x00BFEA1A, 0xA4 bytes), then a tail jump to the out-of-line default constructor 0x00454B5F when the block is not null
// Leaf: ?Alloc@CThingBuildingDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00459308, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CThingBuildingDef@@SIPAVCDefClassBase@@XZ;
//   push 0xA4 = sizeof(CThingBuildingDef) (header assert). Shape: `return new CThingBuildingDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CThingBuildingDef::CThingBuildingDef() 0x00454B5F (??0CThingBuildingDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBUILDINGDEF
#define FABLE_RETAIL_CTHINGBUILDINGDEF_ALLOC
#define FABLE_RETAIL_CTHINGBUILDINGDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CThingBuildingDef.h"

CDefClassBase* FABLE_FASTCALL CThingBuildingDef::Alloc()
{
    return new CThingBuildingDef;
}