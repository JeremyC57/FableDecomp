// CSpecialAbilitiesThunderLightningStormDef::Alloc() -- the def factory: new CSpecialAbilitiesThunderLightningStormDef (operator new 0x00BFEA1A, 0x68 bytes), then a tail jump to the out-of-line default constructor 0x00457F73 when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesThunderLightningStormDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0046063C, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSpecialAbilitiesThunderLightningStormDef@@SIPAVCDefClassBase@@XZ;
//   push 0x68 = sizeof(CSpecialAbilitiesThunderLightningStormDef) (retail push; the header asserts no size). Shape: `return new CSpecialAbilitiesThunderLightningStormDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesThunderLightningStormDef::CSpecialAbilitiesThunderLightningStormDef() 0x00457F73 (??0CSpecialAbilitiesThunderLightningStormDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CSpecialAbilitiesThunderLightningStormDef.h"

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesThunderLightningStormDef::Alloc()
{
    return new CSpecialAbilitiesThunderLightningStormDef;
}