// CAppearanceDef::Alloc() -- the def factory: new CAppearanceDef (operator new 0x00BFEA1A, 0x78 bytes), then a tail jump to the out-of-line default constructor 0x0046A130 when the block is not null
// Leaf: ?Alloc@CAppearanceDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0046CDE6, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAppearanceDef@@SIPAVCDefClassBase@@XZ;
//   push 0x78 = sizeof(CAppearanceDef) (retail push; the header asserts no size). Shape: `return new CAppearanceDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CAppearanceDef::CAppearanceDef() 0x0046A130 (??0CAppearanceDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAPPEARANCEDEF_COMPLETE
#define FABLE_RETAIL_CAPPEARANCEDEF_ALLOC
#define FABLE_RETAIL_CAPPEARANCEDEF_RTTI_DECLS
#define FABLE_RETAIL_CAPPEARANCEDEF_COPY_DECLS
#define FABLE_RETAIL_CAPPEARANCEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CAppearanceDef.h"

CDefClassBase* FABLE_FASTCALL CAppearanceDef::Alloc()
{
    return new CAppearanceDef;
}