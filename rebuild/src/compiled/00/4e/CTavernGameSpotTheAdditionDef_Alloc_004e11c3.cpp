// CTavernGameSpotTheAdditionDef::Alloc() -- the def factory: new CTavernGameSpotTheAdditionDef (operator new 0x00BFEA1A, 0x90 bytes), then a tail jump to the out-of-line default constructor 0x004DED22 when the block is not null
// Leaf: ?Alloc@CTavernGameSpotTheAdditionDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004E11C3, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CTavernGameSpotTheAdditionDef@@SIPAVCDefClassBase@@XZ;
//   push 0x90 = sizeof(CTavernGameSpotTheAdditionDef) (retail push; the header asserts no size). Shape: `return new CTavernGameSpotTheAdditionDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CTavernGameSpotTheAdditionDef::CTavernGameSpotTheAdditionDef() 0x004DED22 (??0CTavernGameSpotTheAdditionDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTAVERNGAMESPOTTHEADDITIONDEF_RTTI_DECLS
#define FABLE_RETAIL_CTAVERNGAMESPOTTHEADDITIONDEF_ALLOC
#define FABLE_RETAIL_CTAVERNGAMESPOTTHEADDITIONDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CTavernGameSpotTheAdditionDef.h"

CDefClassBase* FABLE_FASTCALL CTavernGameSpotTheAdditionDef::Alloc()
{
    return new CTavernGameSpotTheAdditionDef;
}