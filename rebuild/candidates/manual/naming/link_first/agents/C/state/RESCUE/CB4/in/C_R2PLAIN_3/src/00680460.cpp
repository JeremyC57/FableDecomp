// std::__push_heap of pair<EReactionSpeechType, long> -- heap sift-up
// Leaf: ??$__push_heap@PAU?$pair@W4EReactionSpeechType@@J@std@@HU12@V?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@std@@YIXPAU?$pair@W4EReactionSpeechType@@J@0@HHU10@V?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00680460, 79 bytes, `ret 0x10`.  No callees.
// Called by the landed __adjust_heap @ 0x00680750 (same instantiation; its model is reused here).
// The compare is
// a SIGNED dword `cmp [parent],ebx ; jge` (value.first loaded once into ebx), so the key is a long.
// Link-time __fastcall (/Gr algorithm TU): first in ecx, hole in edx, then top, the pair by value
// (8 bytes) and the empty comparator (4 + 8 + 4 = 0x10).  Moves are two dword copies; the drop
// stores ebx and the value's second word.  Byte twin of 0x004CB640.
// Shape: SGI/STLport `__push_heap` (`parent = (hole - 1) / 2; while (hole > top && comp(first[parent], value))`).
enum EReactionSpeechType { REACTION_SPEECH_TYPE_NONE };
template <class K, class V> class CKeyPairCompareLess;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _It, class _Dist, class _Tp, class _Cmp> void __fastcall __push_heap(_It, _Dist, _Dist, _Tp, _Cmp);
}
namespace std { template <> struct pair<EReactionSpeechType, long > {
    EReactionSpeechType m_first;
    unsigned long m_second;
    pair(const pair& other) : m_first(other.m_first), m_second(other.m_second) { }
}; }
typedef std::pair<EReactionSpeechType, long > SPair;

template <> class CKeyPairCompareLess<EReactionSpeechType, long > { public:
    char m_tag;
    bool operator()(const SPair& a, const SPair& b) const { return a.m_first < b.m_first; }
};
typedef CKeyPairCompareLess<EReactionSpeechType, long > SLess;

namespace std {
template <> void __fastcall __push_heap(SPair* first, int hole, int top, SPair value, SLess comp)
{
    int parent = (hole - 1) / 2;
    while (hole > top && comp(first[parent], value)) {
        first[hole] = first[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    first[hole] = value;
}
}
