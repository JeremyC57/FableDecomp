// CCombatTypeDef::Alloc() -- the def factory: new CCombatTypeDef (operator new 0x00BFEA1A, 0xAC bytes), then a tail jump to the out-of-line default constructor 0x00455DA3 when the block is not null
// Leaf: ?Alloc@CCombatTypeDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045C4F4, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CCombatTypeDef@@SIPAVCDefClassBase@@XZ;
//   push 0xAC = sizeof(CCombatTypeDef) (header assert). Shape: `return new CCombatTypeDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CCombatTypeDef::CCombatTypeDef() 0x00455DA3 (??0CCombatTypeDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATTYPEDEF
#define FABLE_RETAIL_CCOMBATTYPEDEF_TRANSFER
#define FABLE_RETAIL_CCOMBATTYPEDEF_ALLOC
#define FABLE_RETAIL_CCOMBATTYPEDEF_RTTI_DECLS
#define FABLE_RETAIL_CCOMBATTYPEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatTypeDef.h"

CDefClassBase* FABLE_FASTCALL CCombatTypeDef::Alloc()
{
    return new CCombatTypeDef;
}