// CSpecialAbilitiesDrainLifeDef::Alloc() -- the def factory: new CSpecialAbilitiesDrainLifeDef (operator new 0x00BFEA1A, 0x70 bytes), then a tail jump to the out-of-line default constructor 0x004578DE when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesDrainLifeDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00460116, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSpecialAbilitiesDrainLifeDef@@SIPAVCDefClassBase@@XZ;
//   push 0x70 = sizeof(CSpecialAbilitiesDrainLifeDef) (header assert). Shape: `return new CSpecialAbilitiesDrainLifeDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesDrainLifeDef::CSpecialAbilitiesDrainLifeDef() 0x004578DE (??0CSpecialAbilitiesDrainLifeDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDRAINLIFEDEF_PASS22
#define FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDEF_TRANSFER
#define FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSpecialAbilitiesDrainLifeDef.h"

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesDrainLifeDef::Alloc()
{
    return new CSpecialAbilitiesDrainLifeDef;
}