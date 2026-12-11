// std::sort(CCharString* first, CCharString* last) -- STLport sort of a CCharString range with the default less<CCharString>: introsort to 16-element runs, then the final insertion sort
// Leaf: ??$sort@PAVCCharString@@@std@@YIXPAVCCharString@@0@Z
// C32X run t1 (in place): the algorithm part moved into namespace std as the STLport 4.6 templates, explicitly instantiated for
//   CCharString* with std::less<CCharString>, so the row and its callees carry the std:: spellings their other users and the leaf callees
//   already have (0x005E19A0 / 0x005E0580 / 0x005E0650 / 0x005E2EB0 / 0x005E1A40 / 0x005E0710 are std:: selves). Was the global ?sort@@YIXPAVCCharString@@0@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E3A50, 115 bytes (+ padding to 128), plain `ret` (__fastcall /Gr algorithm TU: first in ecx ->
//   edi, last in edx -> ebx; no stack arguments).
// Callees: 0x005E3740 __introsort_loop, 0x005E20C0 __insertion_sort, 0x005E19A0 __unguarded_insertion_sort (all the same
//   instantiation). Callers: 0x005DD42A (the CAnimationSet TU) and 0x006A03F8.
// Shape: STLport `if (first != last) { __introsort_loop(first, last, _STLP_VALUE_TYPE(first), __lg(last - first) * 2,
//   __less(_STLP_VALUE_TYPE(first))); __final_insertion_sort(first, last, __less(...)); }` with __lg
//   (`for (k = 0; n != 1; n >>= 1) ++k;`) and __final_insertion_sort (`if (last - first > __stl_threshold) {
//   __insertion_sort(first, first + 16, comp); __unguarded_insertion_sort(first + 16, last, comp); } else
//   __insertion_sort(first, last, comp);`) inlined. The two `less<CCharString>` temporaries share the one `push ecx`
//   frame word (pushed uninitialised: `less` needs a user-written empty constructor, else `less<T>()` stores a zero
//   byte into it), and the element count computed for __lg is reused for the threshold test.
// Label correction: catalogued as `CCharStringPair_SortedRange`; the body is STLport `sort(first, last)`.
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
    less() { }                                             // user-written: `less<T>()` stores no zero byte
    bool operator()(const T& a, const T& b) const { return a < b; }
};

template <class _RandomAccessIter, class _Tp, class _Size, class _Compare>
void __fastcall __introsort_loop(_RandomAccessIter __first, _RandomAccessIter __last, _Tp*, _Size __depth_limit, _Compare __comp);   // 0x005E3740
template <class _RandomAccessIter, class _Compare>
void __fastcall __insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp);   // 0x005E20C0
template <class _RandomAccessIter, class _Compare>
void __fastcall __unguarded_insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp);   // 0x005E19A0

template <class _Size>
inline _Size __lg(_Size __n)
{
    _Size __k;
    for (__k = 0; __n != 1; __n >>= 1)
        ++__k;
    return __k;
}

template <class _Tp>
inline less<_Tp> __less(_Tp*)
{
    return less<_Tp>();
}

template <class _RandomAccessIter, class _Compare>
inline void __final_insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    if (__last - __first > 16) {
        __insertion_sort(__first, __first + 16, __comp);
        __unguarded_insertion_sort(__first + 16, __last, __comp);
    }
    else
        __insertion_sort(__first, __last, __comp);
}

template <class _RandomAccessIter>
void __fastcall sort(_RandomAccessIter __first, _RandomAccessIter __last)
{
    if (__first != __last) {
        __introsort_loop(__first, __last, (CCharString*)0, __lg(__last - __first) * 2, __less((CCharString*)0));
        __final_insertion_sort(__first, __last, __less((CCharString*)0));
    }
}

template void __fastcall sort<CCharString*>(CCharString*, CCharString*);
}
