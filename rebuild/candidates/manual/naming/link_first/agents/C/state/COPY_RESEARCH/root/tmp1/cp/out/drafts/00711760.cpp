// std::vector::~vector() -- (vector<CIVCountedPointer<C3DAnimationTransitionState> >) STLport destructor: destroy every element (out of line), then free the block
// Leaf: ??1?$vector@V?$CIVCountedPointer@VC3DAnimationTransitionState@@@@V?$allocator@V?$CIVCountedPointer@VC3DAnimationTransitionState@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00711760, 37 bytes (+ int3 padding to 48), thiscall, plain `ret`.
// Identity (proven): vector<CIVCountedPointer<C3DAnimationTransitionState> >::~vector; evidence: its only caller is CAnimateThing::CalcInterpolatedMeshAnim 0x0070D940, on its local at esp+0x38 in the teardown sequence; that vector is filled with operator new(0x14) objects whose vtable 0x01265144 has RTTI .?AVC3DAnimationTransitionState@@ (20 bytes in Ego_r.pdb), stored as 4-byte elements with the +4 count incremented (the inline push_back at 0x0070DCA1); its __destroy_aux 0x00710C50 walks 4-byte intrusive pointers; Ego_r.pdb names ??1?$vector@V?$CIVCountedPointer@VC3DAnimationTransitionState@@@@...
// Label: the manifest's "OnReadFinished" is propagated (family H086: six destroy-and-free bodies with an out-of-line __destroy_aux --
//   STLport ~vector (with the inline ~_Vector_base) and the protected _M_clear() that _M_insert_overflow calls have the same
//   code; retail has no identical-code folding, so each address is one (function, element) pair).
// Callees: __destroy_aux<CIVCountedPointer<C3DAnimationTransitionState>*> 0x00710C50 (`__fastcall`, `ret 4`: first ecx, last edx, the __false_type tag by address),
//   free 0x00BFEA14 (allocator::deallocate behind its null test).
// Body: STLport 4.6 -- `_Destroy(_M_start, _M_finish)` then the block freed when non-null. __destroy_aux is the shared template on the
//   shared CIVCountedPointer, kept out of line as in retail; the empty tag temporary lives in the `push ecx` slot.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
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
template std::vector<Handle>::~vector();
