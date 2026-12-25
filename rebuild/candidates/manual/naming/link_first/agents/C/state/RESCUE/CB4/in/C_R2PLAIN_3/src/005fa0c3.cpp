
// Leaf: ??$partial_sort@PAU?$pair@JW4EHeroAbility@@@std@@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@std@@YIXPAU?$pair@JW4EHeroAbility@@@0@00V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@Z
// Body: STLport 4.6 _algo.h front end of __partial_sort 0x005F9D4E (first and middle pass through in ecx / edx)
#pragma optimize("s", on)
enum EHeroAbility { HERO_ABILITY_NONE };
namespace std {
template <class _T1, class _T2> struct pair { _T1 first; _T2 second; pair(const pair& other) : first(other.first), second(other.second) { } };
template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __partial_sort(_RandomAccessIter __first, _RandomAccessIter __middle, _RandomAccessIter __last, _Tp*, _Compare __comp);
}
template <class K, class V> class CKeyPairCompareLess { public:
    bool operator()(const std::pair<K, V>& a, const std::pair<K, V>& b) const { return a.first < b.first; }
};
typedef std::pair<long, EHeroAbility> SElement;
typedef CKeyPairCompareLess<long, EHeroAbility> SCompare;
namespace std {
template <class _RandomAccessIter, class _Compare>
void __fastcall partial_sort(_RandomAccessIter __first, _RandomAccessIter __middle, _RandomAccessIter __last, _Compare __comp)
{
    __partial_sort(__first, __middle, __last, (SElement*)0, __comp);
}
template void __fastcall partial_sort(SElement*, SElement*, SElement*, SCompare);
}
