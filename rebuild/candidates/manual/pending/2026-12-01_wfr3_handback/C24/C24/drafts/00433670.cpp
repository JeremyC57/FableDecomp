// NUISystem::CUIDef::Alloc() -- factory: new CUIDef with the default constructor @ 0x0062FE60 out of line
// Leaf: ?Alloc@CUIDef@NUISystem@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00433670, oracle length 27 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push 0x228 ; call operator new ; test eax,eax ; pop ecx ; je N ; mov ecx,eax ; jmp CUIDef::CUIDef ; N: xor eax,eax ; ret
// A no-argument factory: allocates sizeof(CUIDef) = 0x228 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and tail-jumps into the out-of-line default constructor
// (which returns `this`).
// Ported (wfr3 C24 u12) onto engine/NUISystem_CUIDef.h (the retail branch of the landed constructor row 0x0062FE60, sizeof 0x228
//   asserted there): the constructor call binds ??0CUIDef@NUISystem@@QAE@XZ (Ego_r.pdb / FableWin.pdb; was the global stand-in
//   struct's ??0CUIDef@@QAE@XZ) and the self is the static allocator the header declares under FABLE_RETAIL_CUIDEF_ALLOC,
//   ?Alloc@CUIDef@NUISystem@@SIPAVCDefClassBase@@XZ (Ego_r.pdb / FableWin.pdb; was the free stand-in CUIDef_Alloc).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CUIDEF_ALLOC
#include "fable_string.h"
#include "engine/NUISystem_CUIDef.h"

CDefClassBase* FABLE_FASTCALL NUISystem::CUIDef::Alloc()
{
    return new CUIDef;
}
