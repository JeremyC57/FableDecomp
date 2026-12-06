// CCreatureGenerationFamilyDef::Alloc() -- the def factory: new CCreatureGenerationFamilyDef (operator new 0x00BFEA1A, 0x5C bytes), then a tail jump to the out-of-line default constructor 0x00455FCA when the block is not null
// Leaf: ?Alloc@CCreatureGenerationFamilyDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045C769, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CCreatureGenerationFamilyDef@@SIPAVCDefClassBase@@XZ;
//   push 0x5C = sizeof(CCreatureGenerationFamilyDef) (retail push; the header asserts no size). Shape: `return new CCreatureGenerationFamilyDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CCreatureGenerationFamilyDef::CCreatureGenerationFamilyDef() 0x00455FCA (??0CCreatureGenerationFamilyDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_ALLOC
#define FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCreatureGenerationFamilyDef.h"

CDefClassBase* FABLE_FASTCALL CCreatureGenerationFamilyDef::Alloc()
{
    return new CCreatureGenerationFamilyDef;
}