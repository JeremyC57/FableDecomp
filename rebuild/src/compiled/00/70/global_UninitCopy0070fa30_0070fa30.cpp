// _Uninit_copy<T*> -- placement-copy [first, last) to dest (4-byte counted-pointer elements, allocator by value), return the advanced destination
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070FA30, oracle length 45 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  cmp ecx,edx ; mov eax,[dest] ; je R ; push esi ; (alignment pad) ; L: test eax,eax ; je N ; <copy 4 bytes [ecx] -> [eax] ; addref> ; N: add ecx,0x4 ; add eax,0x4 ; cmp ecx,edx ; jne L ; pop esi ; R: ret 8
// Dinkumware `_Uninit_copy` for a 4-byte element: each copy is a placement new -- VC emits the null
// check on the placement address -- from the source range; the allocator rides along by value
// (a 1-byte class in a 4-byte slot). The element is a counted pointer whose copy constructor bumps the block's reference count when the block is present.
// The speed TU pads the loop head. Fastcall: first in ecx, last in edx. The manifest label is propagated; the element type is modelled by size. One of 7 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/0070fa30 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Descriptive: STLport specialization from native caller 00711a50.
// Leaf: ??$__uninitialized_copy@PAV?$CIVCountedPointer@VC3DAnimationTransitionState@@@@PAV1@@std@@YIPAV?$CIVCountedPointer@VC3DAnimationTransitionState@@@@PAV1@00ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_EARLY_RETURN
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#define FABLE_RETAIL_CANIMATETHING_CACHE_BINDINGS_PASS32
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATE_ORIGINAL_CTORS_PASS23
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE
#include "rebuild_abi.h"
#include "engine/C3DAnimationTransitionState.h"

#include "stlport/fable_containers.h"
typedef CIVCountedPointer<C3DAnimationTransitionState> Handle;
template Handle* __fastcall std::__uninitialized_copy(Handle*,Handle*,Handle*,const std::__false_type&);
