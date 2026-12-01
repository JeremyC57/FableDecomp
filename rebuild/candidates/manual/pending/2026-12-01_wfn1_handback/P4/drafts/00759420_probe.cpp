// std::__partial_sort<pair<EBodyLocation,CWoundMorphs::CEntry>*, pair<..>, CKeyPairCompareLess<..> > -- heap-select the smallest entries into [first, middle) and sort them
// Leaf: ??$__partial_sort@
// WN1D probe (wfn1 P4, 2026-12-01): the STLport template form of the landed 0x00759660 (its prelude), so the self is the spelling
//   0x00759660 binds and sort_heap 0x007590C0 binds its template self. R499-2 check: __make_heap 0x00758C90 and __adjust_heap 0x00758910.
enum EBodyLocation { EBodyLocation_FIRST };

class CWoundMorphs {
public:
    class CEntry {                              // Ego_r.pdb, 40 bytes
    public:
        EBodyLocation Location;                 // +0x00
        long  ReplacingTextureIndex;            // +0x04
        long  ReplacingBumpMapIndex;            // +0x08
        long  WoundTextureIndex;                // +0x0c
        long  WoundBumpMapIndex;                // +0x10
        long  ScarTextureIndex;                 // +0x14
        long  ScarBumpMapIndex;                 // +0x18
        long  FadeToScarDuration;               // +0x1c
        long  TotalDuration;                    // +0x20
        float PermanentScarStrength;            // +0x24
    };
};

namespace std {
template<class T1, class T2> struct pair {
    T1 first;
    T2 second;
    pair(const pair& other) : first(other.first), second(other.second) {}
};
}

typedef std::pair<EBodyLocation, CWoundMorphs::CEntry> SWoundPair;

template<class K, class V> class CKeyPairCompareLess {
public:
    bool operator()(const std::pair<K, V>& a, const std::pair<K, V>& b) const { return a.first < b.first; }
};
typedef CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry> SWoundLess;

namespace std {

template <class _RandomAccessIterator, class _Compare, class _Tp, class _Distance>
void __fastcall __make_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _Compare __comp, _Tp*, _Distance*);   // 0x00758C90

template <class _RandomAccessIterator, class _Distance, class _Tp, class _Compare>
void __fastcall __adjust_heap(_RandomAccessIterator __first, _Distance __holeIndex, _Distance __len, _Tp __val, _Compare __comp);   // 0x00758910

template <class _RandomAccessIterator, class _Compare>
void __fastcall sort_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _Compare __comp);   // 0x007590C0

template <class _RandomAccessIterator, class _Compare>
inline void make_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _Compare __comp)
{
    __make_heap(__first, __last, __comp, (SWoundPair*)0, (int*)0);
}

template <class _RandomAccessIterator, class _Tp, class _Compare, class _Distance>
inline void __pop_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _RandomAccessIterator __result, _Tp __val, _Compare __comp, _Distance*)
{
    *__result = *__first;
    __adjust_heap(__first, _Distance(0), _Distance(__last - __first), __val, __comp);
}

template <class _RandomAccessIterator, class _Tp, class _Compare>
void __fastcall __partial_sort(_RandomAccessIterator __first, _RandomAccessIterator __middle, _RandomAccessIterator __last, _Tp*, _Compare __comp)
{
    make_heap(__first, __middle, __comp);
    for (_RandomAccessIterator __i = __middle; __i < __last; ++__i)
        if (__comp(*__i, *__first))
            __pop_heap(__first, __middle, __i, _Tp(*__i), __comp, (int*)0);
    sort_heap(__first, __middle, __comp);
}

template void __fastcall __partial_sort<SWoundPair*, SWoundPair, SWoundLess>(SWoundPair*, SWoundPair*, SWoundPair*, SWoundPair*, SWoundLess);

}
