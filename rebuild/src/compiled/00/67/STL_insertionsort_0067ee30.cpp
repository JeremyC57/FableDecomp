// std::__insertion_sort(CDegradableInfo* first, CDegradableInfo* last, CDegradableDef::CIsHealth1GTHealth2 comp) -- STLport insertion sort of CDegradableDef's degradation stages by descending HealthPercentage, __linear_insert and __copy_backward inlined: a value above the first element shifts the run up one slot and goes first, anything else goes through the out-of-line __unguarded_linear_insert
// Leaf: ??$__insertion_sort@PAVCDegradableInfo@@VCIsHealth1GTHealth2@CDegradableDef@@@std@@YIXPAVCDegradableInfo@@0VCIsHealth1GTHealth2@CDegradableDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067EE30, 204 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the
// comparator slot on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callee: 0x0067E550 __unguarded_linear_insert(last, value, comp) (landed as global_unguardedlinearinsert_0067e550, which
// names this body as its caller at 0x0067EEDE).
// Shape: the by-value `*i` is a 7-dword `rep movsd` into the frame; `fld ; fcomp [first] ; test ah,41h ; jne` is
// `value > *first`; here (unlike the 12-byte siblings) copy_backward's counted loop is inlined -- the count
// `(i - first) / 28` by the 0x92492493 reciprocal, one `rep movsd` per element moved down (VC7.1 leaves plain
// `inline` copy_backward / __copy_backward / __linear_insert out of line here, so all three are __forceinline); the else arm block-copies `*i`
// again into the argument area for the unguarded insert.
// Inline-budget: FABLE_FORCEINLINE on __linear_insert, copy_backward and __copy_backward -- the one Fable.exe body (204 bytes) holds all three; the shared
//   stlport/fable_containers.h has them as plain functions, which VC7.1 calls here (142 bytes), so they stay in this file.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CDegradableDef.h"
inline bool CDegradableDef::CIsHealth1GTHealth2::operator()(const CDegradableInfo& info1, const CDegradableInfo& info2) const
{
    return info1.HealthPercentage > info2.HealthPercentage;
}
void __fastcall __unguarded_linear_insert(CDegradableInfo* __last, CDegradableInfo __val, CDegradableDef::CIsHealth1GTHealth2 __comp);      // 0x0067E550, under the name that row has
namespace std {
template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
FABLE_FORCEINLINE _BidirectionalIter __copy_backward(_RandomAccessIter __first, _RandomAccessIter __last, _BidirectionalIter __result,
                                                     const random_access_iterator_tag&, _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}
template <class _BI1, class _BI2>
FABLE_FORCEINLINE _BI2 copy_backward(_BI1 __first, _BI1 __last, _BI2 __result)
{
    return __copy_backward(__first, __last, __result, random_access_iterator_tag(), (ptrdiff_t*)0);
}
template <class _RandomAccessIter, class _Tp, class _Compare>
FABLE_FORCEINLINE void __linear_insert(_RandomAccessIter __first, _RandomAccessIter __last, _Tp __val, _Compare __comp)
{
    if (__comp(__val, *__first)) {
        copy_backward(__first, __last, __last + 1);
        *__first = __val;
    }
    else
        ::__unguarded_linear_insert(__last, __val, __comp);
}
template <class _RandomAccessIter, class _Compare>
void __fastcall __insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    if (__first == __last)
        return;
    for (_RandomAccessIter __i = __first + 1; __i != __last; ++__i)
        __linear_insert(__first, __i, *__i, __comp);
}
template void __fastcall __insertion_sort(CDegradableInfo*, CDegradableInfo*, CDegradableDef::CIsHealth1GTHealth2);
}
