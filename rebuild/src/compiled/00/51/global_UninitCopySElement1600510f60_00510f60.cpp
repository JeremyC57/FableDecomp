// _Uninit_copy<SElement16*> -- placement-copy [first, last) to dest (16-byte POD elements), return the advanced dest
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00510F60, oracle length 56 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  cmp ecx,edx ; mov eax,[dest] ; je E ; push esi ; L: test eax,eax ; je S ; (copy 16 bytes) ; S: add ecx,0x10 ; add eax,0x10 ; cmp ecx,edx ; jne L ; pop esi ; E: ret 8
// Dinkumware `_Uninit_copy` (`__fastcall`: first in ecx, last in edx, dest and the by-value
// allocator on the stack) for 16-byte trivially-copyable elements: each element is copied in
// place under the placement-new null test and the advanced destination is returned.
// One of 12 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00510f60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /Gr
// Leaf: ??$__uninitialized_copy@PAVCNavigationTransitionPoint@@PAV1@@std@@YIPAVCNavigationTransitionPoint@@PAV1@00ABU__false_type@0@@Z
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CNAVIGATIONTRANSITIONPOINT_CTOR
#include "stlport/fable_containers.h"
#include "engine/CNavQuadTree.h"
typedef CNavigationTransitionPoint Transition;
namespace std { template Transition* __fastcall __uninitialized_copy(Transition*,Transition*,Transition*,const __false_type&); }
