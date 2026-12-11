// std::__introsort_loop(CCharString* first, CCharString* last, CCharString*, int depth_limit, less<CCharString> comp) -- STLport introsort recursion for a CCharString range: median-of-three quicksort partitions down to 16 elements, heap sort once the depth budget is spent
// Leaf: ??$__introsort_loop@PAVCCharString@@V1@HU?$less@VCCharString@@@std@@@std@@YIXPAVCCharString@@00HU?$less@VCCharString@@@0@@Z
// C32X run t1 (in place): the algorithm part moved into namespace std as the STLport 4.6 templates, explicitly instantiated for
//   CCharString* with std::less<CCharString>, so the row and its callees carry the std:: spellings their other users and the leaf callees
//   already have (0x005E19A0 / 0x005E0580 / 0x005E0650 / 0x005E2EB0 / 0x005E1A40 / 0x005E0710 are std:: selves). Was the global ?__introsort_loop@@YIXPAVCCharString@@00HU?$less@VCCharString@@@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E3740, 142 bytes (+ padding to 144), `ret 0Ch` (__fastcall /Gr algorithm TU: first in ecx ->
//   ebx, last in edx -> edi, then the null value-type pointer, the depth budget and the empty comparator on the stack).
// Callees: 0x005E0580 __median (out of line: returns a const reference), 0x0099EC30 CCharString copy ctor (the by-value
//   pivot `_Tp(__median(...))` built in the argument area), 0x005E0650 __unguarded_partition, itself (recursion on the
//   right part), 0x005E2EB0 __partial_sort (partial_sort(first, last, last, comp) inlined to its core).
// Instantiation: sort<CCharString*> @ 0x005E3A50.
// Shape: STLport `while (last - first > __stl_threshold) { if (depth_limit == 0) { partial_sort(first, last, last, comp);
//   return; } --depth_limit; cut = __unguarded_partition(first, last, _Tp(__median(*first, *(first + (last - first)/2),
//   *(last - 1), comp)), comp); __introsort_loop(cut, last, (_Tp*)0, depth_limit, comp); last = cut; }` -- the size test
//   is `and eax,-4 ; cmp eax,40h`, the decremented budget is stored back to its argument slot, and the comparator push
//   shared by the partition and the partial_sort calls is hoisted above the depth test.
// Label correction: catalogued as `std_sort_QuicksortIntrosort`; the body is STLport `__introsort_loop`.
#include "fable_compiler.h"
struct CBasicStringChar {                                  // CBasicString<char>
    char* PData;
    FABLE_FORCEINLINE long Compare(const CBasicStringChar& other) const
    {
        const char* b = other.PData;
        const char* a = PData;
        for (;;) {
            if (*a == 0 && *b == 0)
                return 0;
            if (*a < *b)
                return -1;
            if (*a > *b)
                return 1;
            ++a;
            ++b;
        }
    }
    bool operator<(const CBasicStringChar& other) const;   // 0x00429950
};

// The comparator's real body (the landed 0x00429950 source) compiled out of line ABOVE its caller: VC7.1 then knows
// the call writes no memory, so the pivot's payload pointer stays in esi across the compare calls (reloaded only
// after the swap's operator= calls), as retail. Without it the pivot word is re-read from its slot after every compare.
#pragma auto_inline(off)
bool CBasicStringChar::operator<(const CBasicStringChar& other) const
{
    return Compare(other) < 0;
}
#pragma auto_inline(on)

class CCharString { public:
    CBasicStringChar* PStringData;
    CCharString(const CCharString& other);                 // 0x0099EC30
    ~CCharString();                                        // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);      // 0x0099EFB0
    bool operator<(const CCharString& other) const
    {
        if (other.PStringData == PStringData)
            return false;
        if (!PStringData)
            return true;
        if (!other.PStringData)
            return false;
        return *PStringData < *other.PStringData;
    }
};

namespace std {
template <class T> struct less {                           // STLport less<T>: empty, passed by value
    bool operator()(const T& a, const T& b) const { return a < b; }
};

template <class _Tp, class _Compare>
const _Tp& __fastcall __median(const _Tp& __a, const _Tp& __b, const _Tp& __c, _Compare __comp);   // 0x005E0580
template <class _RandomAccessIter, class _Tp, class _Compare>
_RandomAccessIter __fastcall __unguarded_partition(_RandomAccessIter __first, _RandomAccessIter __last, _Tp __pivot, _Compare __comp);   // 0x005E0650
template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __partial_sort(_RandomAccessIter __first, _RandomAccessIter __middle, _RandomAccessIter __last, _Tp*, _Compare __comp);   // 0x005E2EB0

template <class _RandomAccessIter, class _Compare>
inline void partial_sort(_RandomAccessIter __first, _RandomAccessIter __middle, _RandomAccessIter __last, _Compare __comp)
{
    __partial_sort(__first, __middle, __last, (CCharString*)0, __comp);
}

template <class _RandomAccessIter, class _Tp, class _Size, class _Compare>
void __fastcall __introsort_loop(_RandomAccessIter __first, _RandomAccessIter __last, _Tp*, _Size __depth_limit, _Compare __comp)
{
    while (__last - __first > 16) {
        if (__depth_limit == 0) {
            partial_sort(__first, __last, __last, __comp);
            return;
        }
        --__depth_limit;
        _RandomAccessIter __cut = __unguarded_partition(__first, __last,
                                                        _Tp(__median(*__first, *(__first + (__last - __first) / 2), *(__last - 1), __comp)),
                                                        __comp);
        __introsort_loop(__cut, __last, (_Tp*)0, __depth_limit, __comp);
        __last = __cut;
    }
}

template void __fastcall __introsort_loop<CCharString*, CCharString, int, less<CCharString> >(CCharString*, CCharString*, CCharString*, int, less<CCharString>);
}
