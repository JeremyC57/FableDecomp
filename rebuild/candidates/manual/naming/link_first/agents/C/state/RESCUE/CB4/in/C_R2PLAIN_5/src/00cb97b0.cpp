// CVectorMap<unsigned___int64::LowerBound(const unsigned __int64& key) -- binary search of the sorted 24-byte entries for the first entry whose key is not below `key`
// Leaf: ?LowerBound@?$CVectorMap@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@@QAEPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@AB_K@Z
// Retail: Fable.exe @ 0x00CB97B0, `__fastcall`, `ret 4`, no callees. Instance CVectorMap<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo, CKeyPairCompareLess<...> >
// (manifest label propagated across byte-identical bodies; the instance is pinned only by the 24-byte entry stride).
// Body: the STLport lower/upper_bound len/half walk: count = Last - First (the `0x2AAAAAAB` multiply); while (count > 0) { half = count / 2;
// middle = first + half; if (middle->first < key) { first = middle + 1; count -= half + 1; } else count = half; } return first.
// Layout: STLport vector {First, Last, EndOfStorage} at +0 (the empty comparator follows it in the real CVectorMap); the
// iterator is a plain entry pointer returned in eax. Key compare is two-word unsigned (`ja`/`jb` on the high half, then the low half); the key is read once before the loop.
// Shape: `count -= half + 1` comes out as `or reg,-1 ; sub ; add` (count += -1 - half).
namespace std { template <class A, class B> struct pair {
    A first;
    B second;
}; }
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CRuntimeScriptedEntityPersist.h"
template <class K, class V> class CKeyPairCompareLess { public:
    bool operator()(const std::pair<K, V>& entry, const K& key) const { return entry.first < key; }
    bool operator()(const K& key, const std::pair<K, V>& entry) const { return key < entry.first; }
};
template <class K, class V, class C> class CVectorMap {
public:
    typedef std::pair<K, V> value_type;
    value_type* First;                                   // +0x00
    value_type* Last;                                    // +0x04
    value_type* EndOfStorage;                            // +0x08
    value_type* LowerBound(const K& key);
};
template <class K, class V, class C>
typename CVectorMap<K, V, C>::value_type* CVectorMap<K, V, C>::LowerBound(const K& key)
{
    value_type* first = First;
    int count = Last - First;
    C comp;
    while (count > 0)
    {
        int half = count / 2;
        value_type* middle = first + half;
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
template class CVectorMap<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo, CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> >;
