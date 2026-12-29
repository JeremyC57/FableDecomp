// std::__insertion_sort(COptimisedVertex::CGroup* first, COptimisedVertex::CGroup* last, bool (__fastcall* comp)(const CGroup&, const CGroup&)) -- STLport insertion sort over a vertex's bone groups ordered by a comparison FUNCTION pointer: every element after the first goes through the out-of-line __linear_insert(first, i, *i, comp)
// Leaf: ??$__insertion_sort@PAVCGroup@COptimisedVertex@QuadricOptimiserInternals@@P6I_NABV123@0@Z@std@@YIXPAVCGroup@COptimisedVertex@QuadricOptimiserInternals@@0P6I_NABV123@1@Z@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD5B50, 54 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the
// comparator on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callee: 0x00AD4880 std::__linear_insert(first, last, value, comp) (manifest "std::_InsertionSort_PartitionHelper" is
// propagated; its only caller is this body). That callee calls the comparator indirectly (`call ebx` with ecx = &value,
// edx = first), so the comparator here is a plain `bool (__fastcall*)(const T&, const T&)` function pointer.
// Label: catalogued as `_Insertion_sort1<pair<long,long>*, CKeyPairCompareLess<long,long> >` (Dinkumware name, propagated
// over byte-identical bodies); the code is STLport's `__insertion_sort`, which hands `*i` BY VALUE to __linear_insert.
// Shape: the element is a POD of two dwords, so the by-value copy is two plain pushes (`push [i+4] ; push [i]`), the
// comparator dword is loaded once into ebp and pushed each iteration. The callee-saved pushes are shrink-wrapped behind
// the two early exits (VC7.1 RTM does this on its own for this loop).
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_CGROUP
#include "engine/QuadricOptimiserTypes.h"
typedef QuadricOptimiserInternals::COptimisedVertex::CGroup CGroup;
typedef bool (__fastcall* PFNGroupCompare)(const CGroup&, const CGroup&);

namespace std {
template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __linear_insert(_RandomAccessIter __first, _RandomAccessIter __last, _Tp __val, _Compare __comp);   // 0x00AD4880

template <class _RandomAccessIter, class _Compare>
void __fastcall __insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    if (__first == __last)
        return;
    for (_RandomAccessIter __i = __first + 1; __i != __last; ++__i)
        __linear_insert(__first, __i, *__i, __comp);
}
template void __fastcall __insertion_sort<CGroup*, PFNGroupCompare>(CGroup*, CGroup*, PFNGroupCompare);
}
