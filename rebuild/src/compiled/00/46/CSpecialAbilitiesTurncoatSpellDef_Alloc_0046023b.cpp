// CSpecialAbilitiesTurncoatSpellDef::Alloc() -- the def factory: new CSpecialAbilitiesTurncoatSpellDef (operator new 0x00BFEA1A, 0x78 bytes), then a tail jump to the out-of-line default constructor 0x00457A83 when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesTurncoatSpellDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0046023B, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSpecialAbilitiesTurncoatSpellDef@@SIPAVCDefClassBase@@XZ;
//   push 0x78 = sizeof(CSpecialAbilitiesTurncoatSpellDef) (retail push; the header asserts no size). Shape: `return new CSpecialAbilitiesTurncoatSpellDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesTurncoatSpellDef::CSpecialAbilitiesTurncoatSpellDef() 0x00457A83 (??0CSpecialAbilitiesTurncoatSpellDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_TRANSFER
#define FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_RTTI_DECLS
#define FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_COPY_DECLS
#define FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_CTOR_DECL
#include "fable_string.h"
#include "engine/CSpecialAbilitiesTurncoatSpellDef.h"

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesTurncoatSpellDef::Alloc()
{
    return new CSpecialAbilitiesTurncoatSpellDef;
}