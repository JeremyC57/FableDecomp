// COpinionOfHeroDef::Alloc() -- the def factory: new COpinionOfHeroDef (operator new 0x00BFEA1A, 0x3C bytes), then a tail jump to the out-of-line default constructor 0x004D3F83 when the block is not null
// Leaf: ?Alloc@COpinionOfHeroDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004D83D9, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@COpinionOfHeroDef@@SIPAVCDefClassBase@@XZ;
//   push 0x3C = sizeof(COpinionOfHeroDef) (header assert). Shape: `return new COpinionOfHeroDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; COpinionOfHeroDef::COpinionOfHeroDef() 0x004D3F83 (??0COpinionOfHeroDef@@QAE@XZ, FableWin.pdb name set only: one PDB; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_COPINIONOFHERODEF_RTTI_DECLS
#define FABLE_RETAIL_COPINIONOFHERODEF_ALLOC
#define FABLE_RETAIL_COPINIONOFHERODEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/COpinionOfHeroDef.h"

CDefClassBase* FABLE_FASTCALL COpinionOfHeroDef::Alloc()
{
    return new COpinionOfHeroDef;
}