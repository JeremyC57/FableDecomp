// CExpressionDef::Alloc() -- the def factory: new CExpressionDef (operator new 0x00BFEA1A, 0x90 bytes), then a tail jump to the out-of-line default constructor 0x00456964 when the block is not null
// Leaf: ?Alloc@CExpressionDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045D70B, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CExpressionDef@@SIPAVCDefClassBase@@XZ;
//   push 0x90 = sizeof(CExpressionDef) (header assert). Shape: `return new CExpressionDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CExpressionDef::CExpressionDef() 0x00456964 (??0CExpressionDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_EXPRESSION_FRAME
#include "fable_string.h"
#include "engine/CExpressionDef.h"

CDefClassBase* FABLE_FASTCALL CExpressionDef::Alloc()
{
    return new CExpressionDef;
}