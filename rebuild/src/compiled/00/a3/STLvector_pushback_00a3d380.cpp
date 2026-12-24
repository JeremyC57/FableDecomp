// std::vector::push_back(const C3DAnimationStateAlpha& x) -- STLport vector<C3DAnimationStateAlpha>::push_back: copy-construct at _M_finish, or grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@VC3DAnimationStateAlpha@@V?$allocator@VC3DAnimationStateAlpha@@@std@@@std@@QAEXABVC3DAnimationStateAlpha@@@Z
// Retail: Fable.exe @ 0x00A3D380, 90 bytes (+ int3 padding), thiscall `ret 4`.
// Caller: 0x00A3C323 in C3DAnimationBlendState::CSharedData's AddCombinationBlend path (the combination-blend vector).
// Callee: vector<C3DAnimationStateAlpha>::_M_insert_overflow @ 0x00A3D060 -- given a same-TU noinline STAND-IN body here
//   (not the real grow code; only its call matters) so the empty __false_type temporary shares x's argument slot as in
//   retail (`lea edx,[esp+0Ch]` = the x slot, pushed as the tag reference).
// Label: catalog "Vector_AddCombinationEntry" is descriptive; this is the STLport member.
// Shape: STLport 4.6 `if (_M_finish != _M_end_of_storage) { _Construct(_M_finish, x); ++_M_finish; } else
//   _M_insert_overflow(_M_finish, x, _IsPODType(), 1UL, true);` -- the implicit copy constructor inline (three vtable
//   stores), `add dword [ecx+4],14h`.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY               // 0x00A3D060
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATE_ORIGINAL_CTORS_PASS23
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_C3DANIMATIONSTATEBASE_VIRTUALS
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA
#define FABLE_RETAIL_CANIMATETHING_CACHE_BINDINGS_PASS32          // the class overrides GetType and Validate
#include "stlport/fable_containers.h"
#include "engine/C3DAnimationStateAlpha.h"
template void std::vector<C3DAnimationStateAlpha>::push_back(const C3DAnimationStateAlpha&);
