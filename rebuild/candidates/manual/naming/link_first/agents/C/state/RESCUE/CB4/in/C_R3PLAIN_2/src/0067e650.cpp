// std::__push_heap(CDegradableInfo*, int, int, CDegradableInfo, CDegradableDef::CIsHealth1GTHealth2) -- STLport heap sift-up: move the hole toward the top while the parent orders before the value, then drop the value in
// Leaf: ??$__push_heap@PAVCDegradableInfo@@HV1@VCIsHealth1GTHealth2@CDegradableDef@@@std@@YIXPAVCDegradableInfo@@HHV1@VCIsHealth1GTHealth2@CDegradableDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067E650, 105 bytes, `ret 0x24`.  No callees.
// Element: CDegradableDef's degradation stages (PDB CDegradableInfo, 28 bytes), sorted from CDegradableDef::Transfer (0x0067E290) with CDegradableDef::CIsHealth1GTHealth2.
// Link-time __fastcall (the algorithm TUs are /Gr): first in ecx, hole in edx, then top, the
// 28-byte record by value and the empty 4-byte comparator on the stack (4 + 28 + 4 = 0x24).
// The record is trivially copyable, so both element moves are `rep movsd` x7.
// Predicate: `fld [parent] ; fcomp [value] ; test ah,41h ; jne` = `parent.HealthPercentage > value.HealthPercentage`.
// Shape: SGI/STLport `__push_heap` -- `parent = (hole - 1) / 2; while (hole > top && comp(first[parent], value))`
// (the Dinkumware `_Top < _Hole` spelling flips the compare to `cmp ebp,edi ; jge`).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDegradableDef.h"
inline bool CDegradableDef::CIsHealth1GTHealth2::operator()(const CDegradableInfo& info1, const CDegradableInfo& info2) const
{
    return info1.HealthPercentage > info2.HealthPercentage;
}
namespace std {
template <class _RandomAccessIterator, class _Distance, class _Tp, class _Compare>
void __fastcall __push_heap(_RandomAccessIterator __first, _Distance __holeIndex, _Distance __topIndex, _Tp __val, _Compare __comp)
{
    _Distance __parent = (__holeIndex - 1) / 2;
    while (__holeIndex > __topIndex && __comp(*(__first + __parent), __val)) {
        *(__first + __holeIndex) = *(__first + __parent);
        __holeIndex = __parent;
        __parent = (__holeIndex - 1) / 2;
    }
    *(__first + __holeIndex) = __val;
}
template void __fastcall __push_heap(CDegradableInfo*, int, int, CDegradableInfo, CDegradableDef::CIsHealth1GTHealth2);
}
