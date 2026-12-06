// CSpecialAbilitiesLightningSpellDef::Alloc() -- the def factory: new CSpecialAbilitiesLightningSpellDef (operator new 0x00BFEA1A, 0x128 bytes), then a tail jump to the out-of-line default constructor 0x00457B8B when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesLightningSpellDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00460439, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSpecialAbilitiesLightningSpellDef@@SIPAVCDefClassBase@@XZ;
//   push 0x128 = sizeof(CSpecialAbilitiesLightningSpellDef) (retail push; the header asserts no size). Shape: `return new CSpecialAbilitiesLightningSpellDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesLightningSpellDef::CSpecialAbilitiesLightningSpellDef() 0x00457B8B (??0CSpecialAbilitiesLightningSpellDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESLIGHTNINGSPELLDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESLIGHTNINGSPELLDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSpecialAbilitiesLightningSpellDef.h"

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesLightningSpellDef::Alloc()
{
    return new CSpecialAbilitiesLightningSpellDef;
}