// CKrakenDef::Alloc() -- the def factory: new CKrakenDef (operator new 0x00BFEA1A, 0x7C bytes), then a tail jump to the out-of-line default constructor 0x004DEF86 when the block is not null
// Leaf: ?Alloc@CKrakenDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004E13AD, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CKrakenDef@@SIPAVCDefClassBase@@XZ;
//   push 0x7C = sizeof(CKrakenDef) (retail push; the header asserts no size). Shape: `return new CKrakenDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CKrakenDef::CKrakenDef() 0x004DEF86 (??0CKrakenDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CKrakenDef.h"

CDefClassBase* FABLE_FASTCALL CKrakenDef::Alloc()
{
    return new CKrakenDef;
}