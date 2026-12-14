// fill<CElement12_00515320*> -- assign value to every element of [first, last) through CElement12_00515320::operator= @ 0x00515320
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A74E20, oracle length 37 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; mov edi,edx ; mov esi,ecx ; cmp esi,edi ; je E ; push ebx ; mov ebx,[value] ; L: push ebx ; mov ecx,esi ; call CElement12_00515320::operator= ; add esi,0xc ; cmp esi,edi ; jne L ; pop ebx ; E: pop edi ; pop esi ; ret 4
// `fill(first, last, value)` (`__fastcall`: first in ecx, last in edx, the value reference on
// the stack) for 12-byte elements with an out-of-line copy-assignment @ 0x00515320.
// One of 12 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a74e20 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$fill@PAV?$CArray@VC2DLineF@@@@V1@@std@@YIXPAV?$CArray@VC2DLineF@@@@0ABV1@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "engine/C2DLineF.h"
#include "engine/CArray.h"

template void std::fill(CArray<C2DLineF>*, CArray<C2DLineF>*, const CArray<C2DLineF>&);
