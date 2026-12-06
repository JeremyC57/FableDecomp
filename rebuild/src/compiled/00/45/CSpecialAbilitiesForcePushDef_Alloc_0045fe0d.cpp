// CSpecialAbilitiesForcePushDef::Alloc() -- the def factory: new CSpecialAbilitiesForcePushDef (operator new 0x00BFEA1A, 0xA4 bytes), then a tail jump to the out-of-line default constructor 0x0045767E when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesForcePushDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045FE0D, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSpecialAbilitiesForcePushDef@@SIPAVCDefClassBase@@XZ;
//   push 0xA4 = sizeof(CSpecialAbilitiesForcePushDef) (header assert). Shape: `return new CSpecialAbilitiesForcePushDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesForcePushDef::CSpecialAbilitiesForcePushDef() 0x0045767E (??0CSpecialAbilitiesForcePushDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESFORCEPUSHDEF
#define FABLE_RETAIL_CSPECIALABILITIESFORCEPUSHDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESFORCEPUSHDEF_COPY_DECLS
#define FABLE_RETAIL_CSPECIALABILITIESFORCEPUSHDEF_RTTI_DECLS
#define FABLE_RETAIL_CSPECIALABILITIESFORCEPUSHDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSpecialAbilitiesForcePushDef.h"

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesForcePushDef::Alloc()
{
    return new CSpecialAbilitiesForcePushDef;
}