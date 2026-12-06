// CHeroMarriageDef::Alloc() -- the def factory: new CHeroMarriageDef (operator new 0x00BFEA1A, 0xC8 bytes), then a tail jump to the out-of-line default constructor 0x0044C29C when the block is not null
// Leaf: ?Alloc@CHeroMarriageDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0044F7E5, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CHeroMarriageDef@@SIPAVCDefClassBase@@XZ;
//   push 0xC8 = sizeof(CHeroMarriageDef) (header assert). Shape: `return new CHeroMarriageDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CHeroMarriageDef::CHeroMarriageDef() 0x0044C29C (??0CHeroMarriageDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCWIFE_MARRY
#define FABLE_RETAIL_CHEROMARRIAGEDEF_ALLOC
#define FABLE_RETAIL_CHEROMARRIAGEDEF_RTTI_DECLS
#define FABLE_RETAIL_CHEROMARRIAGEDEF_COPY_DECLS
#define FABLE_RETAIL_CHEROMARRIAGEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CHeroMarriageDef.h"

CDefClassBase* FABLE_FASTCALL CHeroMarriageDef::Alloc()
{
    return new CHeroMarriageDef;
}