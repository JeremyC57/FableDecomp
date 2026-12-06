// COpinionPersonalityDef::Alloc() -- the def factory: new COpinionPersonalityDef (operator new 0x00BFEA1A, 0x54 bytes), then a tail jump to the out-of-line default constructor 0x00456F71 when the block is not null
// Leaf: ?Alloc@COpinionPersonalityDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045E7B9, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@COpinionPersonalityDef@@SIPAVCDefClassBase@@XZ;
//   push 0x54 = sizeof(COpinionPersonalityDef) (header assert under FABLE_RETAIL_COPINIONPERSONALITYDEF_RETAIL_SIZE). Shape: `return new COpinionPersonalityDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; COpinionPersonalityDef::COpinionPersonalityDef() 0x00456F71 (??0COpinionPersonalityDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: user-declared (FableWin.pdb), user-declared (Ego_r.pdb).
// R4: the retail-size branch FABLE_RETAIL_COPINIONPERSONALITYDEF_RETAIL_SIZE (engine/COpinionPersonalityDef.h): AttitudeEnabled is the 12-byte
//   retail STLport map at +0x44 and ToleranceToBeingHit is at +0x50 (operator= 0x0045E660, Transfer 0x0045E7CF, 0x00681940 `fadd [esi+50h]`).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_COPY_DECLS
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_RETAIL_SIZE
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_ALLOC
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/COpinionPersonalityDef.h"

CDefClassBase* FABLE_FASTCALL COpinionPersonalityDef::Alloc()
{
    return new COpinionPersonalityDef;
}