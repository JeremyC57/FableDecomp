// CPKArray::ReleaseMember_00c61bd0() -- passes the member at +0x4 to the `__cdecl` function @ 0x00BFEB1C
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C61BD0, oracle length 11 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  mov eax, dword ptr [ecx + 4] ; push eax ; call 0xbfeb1c ; pop ecx ; ret 
// Tiny-body shape `ReleaseMember` synthesised from the instruction pattern (the class comes from the
// manifest label when it is a plain class name, else the method is landed under a descriptive
// placeholder); member names are descriptive. 
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c61bd0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1CPKArray@@QAE@XZ
// Flags: /O2 /Oy /W3
// Descriptive: CPKArray owns the array allocated by its constructor and released at emitter offset +0x80.
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_AMBIENT_LISTS_PASS33
#include "libpk/PKCTRRedblackTree.h"

void __cdecl operator delete[](void*);
CPKArray::~CPKArray()
{
    operator delete[](m_pData);
}
