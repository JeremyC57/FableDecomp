// std::vector<std::pair<unsigned long, CAnimationEntry>>::operator=(const vector&) -- (catalog "CAnimationSet::AssignAnimations") Dinkumware vector assignment of 20-byte (key, CAnimationEntry) pairs: reallocate when the source is larger than the capacity, otherwise copy over the live elements and destroy or uninitialised-copy the remainder
// Leaf: ??4CAnimationVector@@QAEAAU0@ABU0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00471865, length 239 bytes, ret 4, returns `this` (ebp frame, /Os code; not LTCG).
// Callees: _Ucopy/allocate-copy @ 0x0047197A (catalog "AnimationVector_AllocCopy"), _M_clear @ 0x00471A4F, copy @ 0x004719CE (catalog "VectorInsert_CopyAnimations"; range end in edx),
// std::__destroy_aux @ 0x00454404 (__fastcall, tag by reference), CAnimationEntry::CAnimationEntry(const CAnimationEntry&) @ 0x00471954.
// Flags: /d2inlS20
// Inline-budget: /d2inlS20 -- retail expands the pair's copy constructor here and calls CAnimationEntry's 0x00471954; without the flag
//   the compiler calls the pair's constructor.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
template std::vector<std::pair<unsigned long, CAnimationEntry> >& std::vector<std::pair<unsigned long, CAnimationEntry> >::operator=(const std::vector<std::pair<unsigned long, CAnimationEntry> >&);
