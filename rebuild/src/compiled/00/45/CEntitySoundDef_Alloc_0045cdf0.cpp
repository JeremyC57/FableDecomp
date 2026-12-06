// CEntitySoundDef::Alloc() -- the def factory: new CEntitySoundDef (operator new 0x00BFEA1A, 0x54 bytes), then a tail jump to the out-of-line default constructor 0x0045647D when the block is not null
// Leaf: ?Alloc@CEntitySoundDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045CDF0, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CEntitySoundDef@@SIPAVCDefClassBase@@XZ;
//   push 0x54 = sizeof(CEntitySoundDef) (retail push; the header asserts no size). Shape: `return new CEntitySoundDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CEntitySoundDef::CEntitySoundDef() 0x0045647D (??0CEntitySoundDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENTITYSOUNDDEF_ALLOC
#define FABLE_RETAIL_CENTITYSOUNDDEF_RTTI_DECLS
#define FABLE_RETAIL_CENTITYSOUNDDEF_COPY_DECLS
#define FABLE_RETAIL_CENTITYSOUNDDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CEntitySoundDef.h"

CDefClassBase* FABLE_FASTCALL CEntitySoundDef::Alloc()
{
    return new CEntitySoundDef;
}