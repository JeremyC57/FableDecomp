// std::__push_heap(std::pair<long, CAIStateGroupBase*>*, int, int, std::pair<long, CAIStateGroupBase*>, CKeyPairCompareGreater<..>) -- heap sift-up for 8-byte (long key, dword value) pairs under a GREATER-key comparator (min-heap)
// Leaf: ??$__push_heap@PAU?$pair@JPAVCAIStateGroupBase@@@std@@HU12@V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@std@@YIXPAU?$pair@JPAVCAIStateGroupBase@@@0@HHU10@V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088C7C0, 79 bytes, `ret 0x10`.  No callees.
// Called by the landed __adjust_heap @ 0x0088CA20 (same instantiation; its model is reused here).
// Label correction: the propagated pair<float,EConversationAttitude> label is wrong -- the compare is
// a SIGNED dword `cmp [parent],ebx ; jle`: the parent moves down while parent.key > value.key.
// Link-time __fastcall (/Gr algorithm TU): first in ecx, hole in edx, then top, the pair by value
// (8 bytes) and the empty comparator (4 + 8 + 4 = 0x10).
// Shape: SGI/STLport `__push_heap` (`parent = (hole - 1) / 2; while (hole > top && comp(first[parent], value))`).
class CAIStateGroupBase;
template <class K, class V> class CKeyPairCompareGreater;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _It, class _Dist, class _Tp, class _Cmp> void __fastcall __push_heap(_It, _Dist, _Dist, _Tp, _Cmp);
}
namespace std { template <> struct pair<long, CAIStateGroupBase* > {
    long m_key;
    unsigned long m_value;
    pair(const pair& other) : m_key(other.m_key), m_value(other.m_value) { }
}; }
typedef std::pair<long, CAIStateGroupBase* > SKeyedPair;

template <> class CKeyPairCompareGreater<long, CAIStateGroupBase* > { public:
    char m_tag;
    bool operator()(const SKeyedPair& a, const SKeyedPair& b) const { return a.m_key > b.m_key; }
};
typedef CKeyPairCompareGreater<long, CAIStateGroupBase* > SKeyGreater;

namespace std {
template <class _It, class _Dist, class _Tp, class _Cmp> void __fastcall __push_heap(_It first, _Dist hole, _Dist top, _Tp value, _Cmp comp)
{
    _Dist parent = (hole - 1) / 2;
    while (hole > top && comp(first[parent], value)) {
        first[hole] = first[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    first[hole] = value;
}
template void __fastcall __push_heap(SKeyedPair*, int, int, SKeyedPair, SKeyGreater);
}
