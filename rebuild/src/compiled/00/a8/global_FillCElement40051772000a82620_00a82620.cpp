// fill<CElement4_00517720*> -- assign value to every element of [first, last) through CElement4_00517720::operator= @ 0x00517720
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A82620, oracle length 37 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; mov edi,edx ; mov esi,ecx ; cmp esi,edi ; je E ; push ebx ; mov ebx,[value] ; L: push ebx ; mov ecx,esi ; call CElement4_00517720::operator= ; add esi,0x4 ; cmp esi,edi ; jne L ; pop ebx ; E: pop edi ; pop esi ; ret 4
// `fill(first, last, value)` (`__fastcall`: first in ecx, last in edx, the value reference on
// the stack) for 4-byte elements with an out-of-line copy-assignment @ 0x00517720.
// One of 12 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00a7a8d0/respell/00a82620 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$fill@PAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@V12@@std@@YIXPAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@0@0ABV10@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;
template void FABLE_FASTCALL std::fill(Lines*, Lines*, const Lines&);
