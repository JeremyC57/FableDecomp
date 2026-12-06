// CSpecialAbilitiesEnflameDef::Alloc() -- the def factory: new CSpecialAbilitiesEnflameDef (operator new 0x00BFEA1A, 0xA8 bytes), then a tail jump to the out-of-line default constructor 0x00457716 when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesEnflameDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045FEC5, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSpecialAbilitiesEnflameDef@@SIPAVCDefClassBase@@XZ;
//   push 0xA8 = sizeof(CSpecialAbilitiesEnflameDef) (retail push; the header asserts no size). Shape: `return new CSpecialAbilitiesEnflameDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesEnflameDef::CSpecialAbilitiesEnflameDef() 0x00457716 (??0CSpecialAbilitiesEnflameDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESENFLAMEDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESENFLAMEDEF_COPY_DECLS
#define FABLE_RETAIL_CSPECIALABILITIESENFLAMEDEF_TRANSFER
#define FABLE_RETAIL_CSPECIALABILITIESENFLAMEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSpecialAbilitiesEnflameDef.h"

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesEnflameDef::Alloc()
{
    return new CSpecialAbilitiesEnflameDef;
}