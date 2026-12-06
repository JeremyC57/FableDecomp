// CAnimatingObjectDef::Alloc() -- the def factory: new CAnimatingObjectDef (operator new 0x00BFEA1A, 0x48 bytes), then a tail jump to the out-of-line default constructor 0x004EA1F0 when the block is not null
// Leaf: ?Alloc@CAnimatingObjectDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004EBA6E, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAnimatingObjectDef@@SIPAVCDefClassBase@@XZ;
//   push 0x48 = sizeof(CAnimatingObjectDef) (retail push; the header asserts no size). Shape: `return new CAnimatingObjectDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CAnimatingObjectDef::CAnimatingObjectDef() 0x004EA1F0 (??0CAnimatingObjectDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CANIMATINGOBJECTDEF_RTTI_DECLS
#define FABLE_RETAIL_CANIMATINGOBJECTDEF_ALLOC
#define FABLE_RETAIL_CANIMATINGOBJECTDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CAnimatingObjectDef.h"

CDefClassBase* FABLE_FASTCALL CAnimatingObjectDef::Alloc()
{
    return new CAnimatingObjectDef;
}