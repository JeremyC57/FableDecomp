// CQuestCardDef::Alloc() -- the def factory: new CQuestCardDef (operator new 0x00BFEA1A, 0x74 bytes), then a tail jump to the out-of-line default constructor 0x004E00BC when the block is not null
// Leaf: ?Alloc@CQuestCardDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004E2333, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CQuestCardDef@@SIPAVCDefClassBase@@XZ;
//   push 0x74 = sizeof(CQuestCardDef) (header assert). Shape: `return new CQuestCardDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CQuestCardDef::CQuestCardDef() 0x004E00BC (??0CQuestCardDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CQUESTCARDDEF_ALLOC
#define FABLE_RETAIL_CQUESTCARDDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CQuestCardDef.h"

CDefClassBase* FABLE_FASTCALL CQuestCardDef::Alloc()
{
    return new CQuestCardDef;
}