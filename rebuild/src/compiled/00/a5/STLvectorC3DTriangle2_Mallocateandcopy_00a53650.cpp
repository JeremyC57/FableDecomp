// Leaf: ??$_M_allocate_and_copy@PBVC3DVectorWord@C3DAnimationSequenceData@@@?$vector@VC3DVectorWord@C3DAnimationSequenceData@@V?$allocator@VC3DVectorWord@C3DAnimationSequenceData@@@std@@@std@@IAEPAVC3DVectorWord@C3DAnimationSequenceData@@IPBV23@0@Z
// std::vector<C3DAnimationSequenceData::C3DVectorWord>::_M_allocate_and_copy(unsigned int n, const C3DVectorWord* first, const C3DVectorWord* last) -- allocate storage for n position words and placement copy [first, last) into it; returns the new block
// Leaf: ??$_M_allocate_and_copy@PBVC3DVectorWord@C3DAnimationSequenceData@@@?$vector@VC3DVectorWord@C3DAnimationSequenceData@@V?$allocator@VC3DVectorWord@C3DAnimationSequenceData@@@std@@@std@@IAEPAVC3DVectorWord@C3DAnimationSequenceData@@IPBV23@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A53650, length 83 bytes (+13 int3 pad), `ret 0Ch`.
// Caller: 0x00A54CFE (vector<C3DVectorWord>::operator= 0x00A54CB0, the reallocating arm). Callee: malloc 0x00BFEA0E.
// Identity: catalogued as `Array_Copy_Construct`. Element (Ego_r.pdb): C3DAnimationSequenceData::C3DVectorWord {short X, Y, Z}, as in its only caller.
// Shape: STLport 4.x `_M_allocate_and_copy` verbatim: the malloc allocator's `n != 0 ? malloc(n * 6) : 0` (`lea ; shl`),
//   then `__uninitialized_copy(first, last, result, __false_type())` inlined (placement null test, the 6-byte block copy
//   through ebx/ebp, the destination strength-reduced as result - first + cur); `this` is never read and the new
//   block (not the advanced pointer) is returned in eax. `__uninitialized_copy` is `__forceinline` (plain inline leaves it
//   out of line here, a separate COMDAT call).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE        // expanded in this body (0x00A5367A)
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22    // protected, as in _vector.h
#define FABLE_RETAIL_C3DANIMATIONSEQUENCEDATA_READ
#include "stlport/fable_containers.h"
#include "engine/C3DAnimationSequenceData.h"
typedef C3DAnimationSequenceData::C3DVectorWord Word;
template Word* std::vector<Word>::_M_allocate_and_copy<const Word*>(unsigned int, const Word*, const Word*);
