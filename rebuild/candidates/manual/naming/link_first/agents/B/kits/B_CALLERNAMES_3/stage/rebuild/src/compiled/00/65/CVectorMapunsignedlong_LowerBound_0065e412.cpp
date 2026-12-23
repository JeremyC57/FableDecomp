// CVectorMap<unsigned_long::LowerBound(const unsigned long& key) -- binary search of the sorted 12-byte entries for the first entry whose key is not below `key`
// Leaf: ?LowerBound@?$CVectorMap@KVCSoundPair@@V?$CKeyPairCompareLess@KVCSoundPair@@@@@@QBEPBU?$pair@KVCSoundPair@@@std@@ABK@Z
// Retail: Fable.exe @ 0x0065E412, `__fastcall`, `ret 4`, no callees. Instance CVectorMap<unsigned long, SValue8, CKeyPairCompareLess<...> >
// (manifest label propagated across byte-identical bodies; the instance is pinned only by the 12-byte entry stride).
// Body: the STLport lower/upper_bound len/half walk: count = Last - First (a `push 0xc ; pop ecx ; idiv` (size-optimised TU)); while (count > 0) { half = count / 2;
// middle = first + half; if (middle->first < key) { first = middle + 1; count -= half + 1; } else count = half; } return first.
// Layout: STLport vector {First, Last, EndOfStorage} at +0 (the empty comparator follows it in the real CVectorMap); the
// iterator is a plain entry pointer returned in eax. Key compare is unsigned `jae`/`jb`; the key is read once before the loop.
// Shape: `count -= half + 1` comes out as `or reg,-1 ; sub ; add` (count += -1 - half). Under the size pragma the count
// is declared BEFORE the first pointer (first-declared-first gives the swapped esi/edi allocation).
#pragma optimize("s", on)
namespace std {
template <class A, class B> struct pair {
    A first;
    B second;
};
}
#define FABLE_RETAIL_CSOUNDPAIR_ORIGINAL_CTORS
#include "rebuild_abi.h"
#include "engine/CSoundPair.h"
template <class K, class V> class CKeyPairCompareLess { public:
    bool operator()(const std::pair<K, V>& entry, const K& key) const { return entry.first < key; }
    bool operator()(const K& key, const std::pair<K, V>& entry) const { return key < entry.first; }
};
template <class K, class V, class C> class CVectorMap {
public:
    typedef std::pair<K, V> value_type;
    typedef const value_type* const_iterator;
    value_type* First;                                   // +0x00
    value_type* Last;                                    // +0x04
    value_type* EndOfStorage;                            // +0x08
    const_iterator LowerBound(const K& key) const;
};
template <class K, class V, class C>
typename CVectorMap<K, V, C>::const_iterator CVectorMap<K, V, C>::LowerBound(const K& key) const
{
    int count = Last - First;
    const value_type* first = First;
    C comp;
    while (count > 0)
    {
        int half = count / 2;
        const value_type* middle = first + half;
        if (comp(*middle, key))
        {
            first = middle + 1;
            count -= half + 1;
        }
        else
            count = half;
    }
    return first;
}
template class CVectorMap<unsigned long, CSoundPair, CKeyPairCompareLess<unsigned long, CSoundPair> >;