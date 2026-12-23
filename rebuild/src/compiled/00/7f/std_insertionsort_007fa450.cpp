// std::__insertion_sort(CThing** first, CThing** last, CThingCompare_BestForTargeting2 comp) -- STLport insertion sort of the targeting candidates: walk the range, moving each candidate the comparator ranks above the first to the front (memmove) or sliding it down with __unguarded_linear_insert
// Leaf: ??$__insertion_sort@PAPAVCThing@@VCThingCompare_BestForTargeting2@@@std@@YIXPAPAVCThing@@0VCThingCompare_BestForTargeting2@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetLengthSquared respelled GetSquaredMagnitude (the header / FableWin.pdb method, same computation).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FA450, 441 bytes, /Gr `__fastcall` (first ecx, last edx, the 52-byte
//   comparator by value on the stack, `ret 34h`).
// Identity: called twice by __final_insertion_sort 0x007FA830 (landed; its 16-element head and the short-range path);
//   the catalog's "Things_InsertionSortByCompare" is descriptive. STLport spelling `__insertion_sort` (the Ego_r
//   `_Insertion_sort` name the manifest gives 0x007FA610 is the Dinkumware one; 0x007FA610 is STLport's
//   __unguarded_insertion_sort wrapper).
// Callees: CThingCompare_BestForTargeting2::GetThingCompareMultiplier 0x007F9E70, CThing::GetPos 0x004C73D0,
//   CVectorCompare_BestForTargeting::GetCompareValueForPoint 0x007F9660 (the landed operator() 0x007F9F00 inlined),
//   memmove 0x00BFEAE6, __unguarded_linear_insert(last, val, comp) 0x007FA0E0 (landed).
// Shape: STLport `if (first == last) return; for (i = first + 1; i != last; ++i) __linear_insert(first, i,
//   _STLP_VALUE_TYPE(first), comp);` with the inline __linear_insert (`val = *last; if (comp(val, *first)) {
//   copy_backward(first, last, last + 1); *first = val; } else __unguarded_linear_insert(last, val, comp);`) and
//   STLport's trivial copy_backward (`n = (char*)last - (char*)first; if (n > 0) memmove((char*)result - n, first, n)`).
//   The by-value comparator of the inlined __linear_insert is copied into a local once, ahead of the loop.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTCENEMY_QUERIES
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_BODIES
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_LENGTH_HELPER
#define FABLE_RETAIL_CTHINGCOMPARE_BESTFORTARGETING2_BODIES
#define FABLE_RETAIL_TARGETING_THING_POINTER_ORDER
#define FABLE_RETAIL_TARGETING_THING_POINTER_ORDER_BODY
#include <math.h>
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCompare_BestForTargeting2.h"
extern "C" void* __cdecl memmove(void* dst, const void* src, unsigned int n);   // 0x00BFEAE6

namespace std {
inline void* __copy_trivial_backward(const void* __first, const void* __last, void* __result)
{
    const int _Num = (const char*)__last - (const char*)__first;
    return (_Num > 0) ? memmove((char*)__result - _Num, __first, _Num) : 0;
}
template <class _Tp>
inline _Tp** copy_backward(_Tp** __first, _Tp** __last, _Tp** __result)
{
    return (_Tp**)__copy_trivial_backward(__first, __last, __result);
}

template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __unguarded_linear_insert(_RandomAccessIter __last, _Tp __val, _Compare __comp);   // 0x007FA0E0

template <class _RandomAccessIter, class _Tp, class _Compare>
inline void __linear_insert(_RandomAccessIter __first, _RandomAccessIter __last, _Tp*, _Compare __comp)
{
    _Tp __val = *__last;
    if (__comp(__val, *__first)) {
        copy_backward(__first, __last, __last + 1);
        *__first = __val;
    }
    else
        __unguarded_linear_insert(__last, __val, __comp);
}

template <class _RandomAccessIter, class _Compare>
void __fastcall __insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    if (__first == __last) return;
    for (_RandomAccessIter __i = __first + 1; __i != __last; ++__i)
        __linear_insert(__first, __i, (CThing**)0, __comp);
}

template void __fastcall __insertion_sort(CThing**, CThing**, CThingCompare_BestForTargeting2);
}
