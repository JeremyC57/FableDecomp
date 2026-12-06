// CSpecialAbilitiesBulletTimeDef::Alloc() -- the def factory: new CSpecialAbilitiesBulletTimeDef (operator new 0x00BFEA1A, 0x18C bytes), then a tail jump to the out-of-line default constructor 0x00457537 when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesBulletTimeDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045FD35, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSpecialAbilitiesBulletTimeDef@@SIPAVCDefClassBase@@XZ;
//   push 0x18C = sizeof(CSpecialAbilitiesBulletTimeDef) (retail push; the header asserts no size). Shape: `return new CSpecialAbilitiesBulletTimeDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesBulletTimeDef::CSpecialAbilitiesBulletTimeDef() 0x00457537 (??0CSpecialAbilitiesBulletTimeDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESBULLETTIMEDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESBULLETTIMEDEF_COPY_DECLS
#define FABLE_RETAIL_CSPECIALABILITIESBULLETTIMEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSpecialAbilitiesBulletTimeDef.h"

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesBulletTimeDef::Alloc()
{
    return new CSpecialAbilitiesBulletTimeDef;
}