// CContainerRewardHeroDef::Alloc() -- the def factory: new CContainerRewardHeroDef (operator new 0x00BFEA1A, 0x34 bytes), then a tail jump to the out-of-line default constructor 0x004E247A when the block is not null
// Leaf: ?Alloc@CContainerRewardHeroDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004E3C81, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CContainerRewardHeroDef@@SIPAVCDefClassBase@@XZ;
//   push 0x34 = sizeof(CContainerRewardHeroDef) (retail push; the header asserts no size). Shape: `return new CContainerRewardHeroDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CContainerRewardHeroDef::CContainerRewardHeroDef() 0x004E247A (??0CContainerRewardHeroDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#define FABLE_RETAIL_CCONTAINERREWARDHERODEF_ALLOC
#define FABLE_RETAIL_CCONTAINERREWARDHERODEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CContainerRewardHeroDef.h"

CDefClassBase* FABLE_FASTCALL CContainerRewardHeroDef::Alloc()
{
    return new CContainerRewardHeroDef;
}