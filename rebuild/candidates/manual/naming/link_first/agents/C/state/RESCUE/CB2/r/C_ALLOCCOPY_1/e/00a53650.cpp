// std::vector<C3DTriangle2>::_M_allocate_and_copy(unsigned int n, const C3DTriangle2* first, const C3DTriangle2* last) -- allocate storage for n triangles and placement copy [first, last) into it; returns the new block
// Leaf: ?_M_allocate_and_copy@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A53650, length 83 bytes (+13 int3 pad), `ret 0Ch`.
// Caller: 0x00A54CFE (vector<C3DTriangle2>::operator=, the reallocating arm). Callee: malloc 0x00BFEA0E.
// Identity: catalogued as `Array_Copy_Construct`. Element (Ego_r.pdb): C3DTriangle2 = unsigned short VertexIndex[3].
// Shape: STLport 4.x `_M_allocate_and_copy` verbatim: the malloc allocator's `n != 0 ? malloc(n * 6) : 0` (`lea ; shl`),
//   then `__uninitialized_copy(first, last, result, __false_type())` inlined (placement null test, the 6-byte block copy
//   through ebx/ebp, the destination strength-reduced as result - first + cur); `this` is never read and the new
//   block (not the advanced pointer) is returned in eax. `__uninitialized_copy` is `__forceinline` (plain inline leaves it
//   out of line here, a separate COMDAT call).
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DANIMATIONSEQUENCEDATA_READ
#include "stlport/fable_containers.h"
#include "engine/C3DAnimationSequenceData.h"
template C3DAnimationSequenceData::C3DVectorWord* std::vector<C3DAnimationSequenceData::C3DVectorWord >::_M_allocate_and_copy<const C3DAnimationSequenceData::C3DVectorWord*>(unsigned int, const C3DAnimationSequenceData::C3DVectorWord*, const C3DAnimationSequenceData::C3DVectorWord*);
