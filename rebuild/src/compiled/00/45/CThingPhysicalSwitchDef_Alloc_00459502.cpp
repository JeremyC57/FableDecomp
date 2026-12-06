// CThingPhysicalSwitchDef::Alloc() -- the def factory: new CThingPhysicalSwitchDef (operator new 0x00BFEA1A, 0x94 bytes), then a tail jump to the out-of-line default constructor 0x00454F7C when the block is not null
// Leaf: ?Alloc@CThingPhysicalSwitchDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00459502, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CThingPhysicalSwitchDef@@SIPAVCDefClassBase@@XZ;
//   push 0x94 = sizeof(CThingPhysicalSwitchDef) (header assert). Shape: `return new CThingPhysicalSwitchDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CThingPhysicalSwitchDef::CThingPhysicalSwitchDef() 0x00454F7C (??0CThingPhysicalSwitchDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGPHYSICALSWITCHDEF_ALLOC
#define FABLE_RETAIL_CTHINGPHYSICALSWITCHDEF_COPY_DECLS
#define FABLE_RETAIL_CTHINGPHYSICALSWITCHDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CThingPhysicalSwitchDef.h"

CDefClassBase* FABLE_FASTCALL CThingPhysicalSwitchDef::Alloc()
{
    return new CThingPhysicalSwitchDef;
}