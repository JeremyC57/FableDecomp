// CSpecialAbilitiesHealLifeDef::Alloc() -- the def factory: new CSpecialAbilitiesHealLifeDef (operator new 0x00BFEA1A, 0x60 bytes), then a tail jump to the out-of-line default constructor 0x00457973 when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesHealLifeDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0046016A, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSpecialAbilitiesHealLifeDef@@SIPAVCDefClassBase@@XZ;
//   push 0x60 = sizeof(CSpecialAbilitiesHealLifeDef) (header assert). Shape: `return new CSpecialAbilitiesHealLifeDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesHealLifeDef::CSpecialAbilitiesHealLifeDef() 0x00457973 (??0CSpecialAbilitiesHealLifeDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESHEALLIFEDEF_COPY_DECLS
#define FABLE_RETAIL_CTCHEALLIFE_START_ORIGINAL
#define FABLE_RETAIL_CSPECIALABILITIESHEALLIFEDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESHEALLIFEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSpecialAbilitiesHealLifeDef.h"

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesHealLifeDef::Alloc()
{
    return new CSpecialAbilitiesHealLifeDef;
}