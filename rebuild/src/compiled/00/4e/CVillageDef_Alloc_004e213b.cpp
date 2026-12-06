// CVillageDef::Alloc() -- the def factory: new CVillageDef (operator new 0x00BFEA1A, 0x10C bytes), then a tail jump to the out-of-line default constructor 0x004DFF04 when the block is not null
// Leaf: ?Alloc@CVillageDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004E213B, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CVillageDef@@SIPAVCDefClassBase@@XZ;
//   push 0x10C = sizeof(CVillageDef) (retail push; the header asserts no size). Shape: `return new CVillageDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CVillageDef::CVillageDef() 0x004DFF04 (??0CVillageDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CVillageDef.h"

CDefClassBase* FABLE_FASTCALL CVillageDef::Alloc()
{
    return new CVillageDef;
}