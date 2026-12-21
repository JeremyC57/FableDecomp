// struct std::pair<unsigned long, class CRandomAppearanceMorph::CTextureMorph> * __fastcall std::__copy_backward<struct std::pair<unsigned long, class CRandomAppearanceMorph::CTextureMorph> *, struct st
// Leaf: ??$__copy_backward@PAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@PAU12@H@std@@YIPAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086A5C0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x0086C5C0 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?CopyBackward_SElement12_0086a5c0@@YIPAUSElement12@@PAU1@00USRandomAccessIteratorTag@@PAJ@Z.
// Model: the caller 0x0086C5C0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#include "fable_compiler.h"
class CRandomAppearanceMorph
{
public:
    class CTextureMorph                               
    {
    public:
        unsigned long NewTexture;                     
        unsigned long GroupID;                        
    };
};
namespace std {
struct random_access_iterator_tag { random_access_iterator_tag() { } };
struct __false_type { __false_type() { } };
template <class _T1, class _T2> struct pair
{
    _T1 first;                                        
    _T2 second;                                       
    pair(const pair& __o) : first(__o.first), second(__o.second) { }    
};
#pragma auto_inline(off)
template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
__declspec(noinline) _BidirectionalIter __fastcall __copy_backward(_RandomAccessIter __first, _RandomAccessIter __last,
    _BidirectionalIter __result, const random_access_iterator_tag&, _Distance*)                     
{
    for (_Distance __n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}
template <class _RandomAccessIter, class _Tp, class _Compare>
__declspec(noinline) void __fastcall __unguarded_linear_insert(_RandomAccessIter __last, _Tp __val, _Compare __comp)    
{
    _RandomAccessIter __next = __last;
    --__next;
    while (__comp(__val, *__next)) {
        *__last = *__next;
        __last = __next;
        --__next;
    }
    *__last = __val;
}
#pragma auto_inline()
template <class _Tp>
FABLE_FORCEINLINE _Tp* __copy_backward_ptrs(_Tp* __first, _Tp* __last, _Tp* __result, const __false_type&)
{
    return __copy_backward(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
template <class _Tp>
FABLE_FORCEINLINE _Tp* copy_backward(_Tp* __first, _Tp* __last, _Tp* __result)
{
    return __copy_backward_ptrs(__first, __last, __result, __false_type());
}
template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __linear_insert(_RandomAccessIter __first, _RandomAccessIter __last, _Tp __val, _Compare __comp)
{
    if (__comp(__val, *__first)) {
        copy_backward(__first, __last, __last + 1);
        *__first = __val;
    }
    else
        __unguarded_linear_insert(__last, __val, __comp);
}
}
template <class K, class V> class CKeyPairCompareLess
{
public:
    bool operator()(const std::pair<K, V>& a, const std::pair<K, V>& b) const { return a.first < b.first; }
};
typedef std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> TTextureMorphPair;
template std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> * __fastcall std::__copy_backward<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> *, std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> *, int>(std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> *, std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> *, std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> *, std::random_access_iterator_tag const &, int *);
