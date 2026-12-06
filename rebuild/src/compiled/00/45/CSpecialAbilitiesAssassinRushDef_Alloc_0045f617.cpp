// CSpecialAbilitiesAssassinRushDef::Alloc() -- the def factory: new CSpecialAbilitiesAssassinRushDef (operator new 0x00BFEA1A, 0x8C bytes), then a tail jump to the out-of-line default constructor 0x00457073 when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesAssassinRushDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045F617, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSpecialAbilitiesAssassinRushDef@@SIPAVCDefClassBase@@XZ;
//   push 0x8C = sizeof(CSpecialAbilitiesAssassinRushDef) (header assert). Shape: `return new CSpecialAbilitiesAssassinRushDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesAssassinRushDef::CSpecialAbilitiesAssassinRushDef() 0x00457073 (??0CSpecialAbilitiesAssassinRushDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESASSASSINRUSHDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESASSASSINRUSHDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSpecialAbilitiesAssassinRushDef.h"

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesAssassinRushDef::Alloc()
{
    return new CSpecialAbilitiesAssassinRushDef;
}