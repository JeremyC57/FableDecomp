// CSpecialAbilitiesBerserkDef::Alloc() -- the def factory: new CSpecialAbilitiesBerserkDef (operator new 0x00BFEA1A, 0x188 bytes), then a tail jump to the out-of-line default constructor 0x004572CE when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesBerserkDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045FAA3, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSpecialAbilitiesBerserkDef@@SIPAVCDefClassBase@@XZ;
//   push 0x188 = sizeof(CSpecialAbilitiesBerserkDef) (retail push; the header asserts no size). Shape: `return new CSpecialAbilitiesBerserkDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesBerserkDef::CSpecialAbilitiesBerserkDef() 0x004572CE (??0CSpecialAbilitiesBerserkDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESBERSERKDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESBERSERKDEF_COPY_DECLS
#define FABLE_RETAIL_CSPECIALABILITIESBERSERKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSpecialAbilitiesBerserkDef.h"

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesBerserkDef::Alloc()
{
    return new CSpecialAbilitiesBerserkDef;
}