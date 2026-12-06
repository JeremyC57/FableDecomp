// CHeroExperienceDef::Alloc() -- the def factory: new CHeroExperienceDef (operator new 0x00BFEA1A, 0xB4 bytes), then a tail jump to the out-of-line default constructor 0x004EB9E8 when the block is not null
// Leaf: ?Alloc@CHeroExperienceDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004EBAE7, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CHeroExperienceDef@@SIPAVCDefClassBase@@XZ;
//   push 0xB4 = sizeof(CHeroExperienceDef) (header assert). Shape: `return new CHeroExperienceDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CHeroExperienceDef::CHeroExperienceDef() 0x004EB9E8 (??0CHeroExperienceDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CATTACKHISTORYCOMBO
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_TRANSFER
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_RTTI_DECLS
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_ALLOC
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CHeroExperienceDef.h"

CDefClassBase* FABLE_FASTCALL CHeroExperienceDef::Alloc()
{
    return new CHeroExperienceDef;
}