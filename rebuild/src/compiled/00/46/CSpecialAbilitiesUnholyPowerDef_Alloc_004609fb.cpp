// CSpecialAbilitiesUnholyPowerDef::Alloc() -- the def factory: new CSpecialAbilitiesUnholyPowerDef (operator new 0x00BFEA1A, 0xFC bytes), then a tail jump to the out-of-line default constructor 0x004581F8 when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesUnholyPowerDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004609FB, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSpecialAbilitiesUnholyPowerDef@@SIPAVCDefClassBase@@XZ;
//   push 0xFC = sizeof(CSpecialAbilitiesUnholyPowerDef) (retail push; the header asserts no size). Shape: `return new CSpecialAbilitiesUnholyPowerDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesUnholyPowerDef::CSpecialAbilitiesUnholyPowerDef() 0x004581F8 (??0CSpecialAbilitiesUnholyPowerDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESUNHOLYPOWERDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESUNHOLYPOWERDEF_RTTI_DECLS
#define FABLE_RETAIL_CSPECIALABILITIESUNHOLYPOWERDEF_COPY_DECLS
#define FABLE_RETAIL_CSPECIALABILITIESUNHOLYPOWERDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSpecialAbilitiesUnholyPowerDef.h"

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesUnholyPowerDef::Alloc()
{
    return new CSpecialAbilitiesUnholyPowerDef;
}