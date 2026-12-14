// std::vector<CCountedPointer<T>>::push_back(const CCountedPointer<T>&) -- retail VC6-era vector: when there is
// spare capacity the element is placement-copied at `last` (the counted-pointer copy constructor bumps the
// pointee's reference count) and `last` advances; otherwise the out-of-line grow-and-insert runs.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00711C50, length 57 bytes.
// Callees: CRetailVector::_M_insert_overflow 0x00711A50 (where, value, tag, count, count -- the 12-byte slot
//          temporary `lea edx,[esp+0Ch]` is the empty tag homed in the dead argument slot).
// The `test eax,eax` before the inline copy is the compiler's own placement-new null check; the pointee's
// reference count lives at +4 of the object (`inc dword ptr [edx+4]`).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/00711c50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?push_back@?$vector@V?$CIVCountedPointer@VC3DAnimationTransitionState@@@@V?$allocator@V?$CIVCountedPointer@VC3DAnimationTransitionState@@@@@std@@@std@@QAEXABV?$CIVCountedPointer@VC3DAnimationTransitionState@@@@@Z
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
template void std::vector<Handle>::push_back(const Handle&);
