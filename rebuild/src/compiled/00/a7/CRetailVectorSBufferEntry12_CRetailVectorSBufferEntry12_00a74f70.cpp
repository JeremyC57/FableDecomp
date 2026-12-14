// CRetailVector_SBufferEntry12::~CRetailVector_SBufferEntry12() -- destroy each 12-byte element (free its buffer when set), then free the element array
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A74F70, oracle length 57 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push esi ; mov ebx,ecx ; mov esi,[ebx] ; push edi ; mov edi,[ebx+4] ; cmp esi,edi ; je F ; L: mov eax,[esi] ; test eax,eax ; je N ; push eax ; call free ; add esp,4 ; N: add esi,0xc ; cmp esi,edi ; jne L ; F: mov ebx,[ebx] ; test ebx,ebx ; je R ; push ebx ; call free ; add esp,4 ; R: pop edi ; pop esi ; pop ebx ; ret
// Destructor of a retail vector {first, last, end} of 12-byte entries whose first member is a
// malloc'd buffer: every element's inline destructor frees its buffer (free @ 0x00BFEA14,
// null-checked), then the element array itself is freed. `last` is cached in a named local
// because the loop body calls. The manifest label (`Vector_DeleteAllElements_Impl`) is
// propagated; the classes are named by shape. One of 13 bodies.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a74f70 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?_M_clear@?$vector@V?$CArray@VC2DLineF@@@@V?$allocator@V?$CArray@VC2DLineF@@@@@std@@@std@@IAEXXZ
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_OUTOFLINE
#include "engine/C2DLineF.h"
#include "engine/CArray.h"

typedef CArray<C2DLineF> Lines;
template void std::vector<Lines>::_M_clear();
