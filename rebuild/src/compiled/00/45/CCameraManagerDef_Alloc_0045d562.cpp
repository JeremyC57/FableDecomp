// CCameraManagerDef::Alloc() -- the def factory: new CCameraManagerDef (operator new 0x00BFEA1A, 0x74 bytes), then a tail jump to the out-of-line default constructor 0x00456795 when the block is not null
// Leaf: ?Alloc@CCameraManagerDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045D562, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CCameraManagerDef@@SIPAVCDefClassBase@@XZ;
//   push 0x74 = sizeof(CCameraManagerDef) (header assert). Shape: `return new CCameraManagerDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CCameraManagerDef::CCameraManagerDef() 0x00456795 (??0CCameraManagerDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_HEIGHTLIMITS_PASS24
#define FABLE_RETAIL_CCAMERAMANAGERDEF_ALLOC
#define FABLE_RETAIL_CCAMERAMANAGERDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCameraManagerDef.h"

CDefClassBase* FABLE_FASTCALL CCameraManagerDef::Alloc()
{
    return new CCameraManagerDef;
}