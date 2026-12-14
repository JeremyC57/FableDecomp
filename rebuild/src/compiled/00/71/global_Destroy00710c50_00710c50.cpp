// _Destroy_range<CCountedPointer*> -- release every counted pointer in [first, last) (count at +4, virtual slot 1 destroys at zero, field nulled)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00710C50, oracle length 50 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; mov edi,edx ; mov esi,ecx ; cmp esi,edi ; je R ; (pad) ; L: mov ecx,[esi] ; test ecx,ecx ; je N ; dec dword ptr [ecx+4] ; jne Z ; mov eax,[ecx] ; call [eax+4] ; Z: mov dword ptr [esi],0 ; N: ; add esi,0x4 ; cmp esi,edi ; jne L ; R: pop edi ; pop esi ; ret 4
// Dinkumware `_Destroy_range` over 4-byte elements: each counted pointer releases its object through CObject::Release (the count at +4, virtual slot 1 at zero) and nulls its field. Fastcall: first in ecx, last in edx; a trailing stack argument (the allocator) is unused. The manifest label is
// propagated; the element type is opaque. One of 8 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/00710c50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Descriptive: STLport specialization from native caller 00711760.
// Leaf: ??$__destroy_aux@PAV?$CIVCountedPointer@VC3DAnimationTransitionState@@@@@std@@YIXPAV?$CIVCountedPointer@VC3DAnimationTransitionState@@@@0ABU__false_type@0@@Z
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
template void __fastcall std::__destroy_aux(Handle*,Handle*,const std::__false_type&);
