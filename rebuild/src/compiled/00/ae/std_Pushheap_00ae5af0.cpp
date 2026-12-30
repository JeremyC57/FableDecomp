// Leaf: ??$__push_heap@PAU?$pair@JK@std@@HU12@U?$less@U?$pair@JK@std@@@2@@std@@YIXPAU?$pair@JK@0@HHU10@U?$less@U?$pair@JK@std@@@0@@Z
// std::__push_heap over std::pair<long, unsigned long> with std::less (caller: __adjust_heap 0x00AE5FB0).
// Flags: /Gr
// Retail: Fable.exe @ 0x00AE5AF0, 87 bytes (/O2, rotated loop).
namespace std {
template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };
template <class _T1, class _T2> inline bool operator<(const pair<_T1, _T2>& __x, const pair<_T1, _T2>& __y)
{
    return __x.first < __y.first || !(__y.first < __x.first) && __x.second < __y.second;
}
template <class _Tp> struct less { bool operator()(const _Tp& __x, const _Tp& __y) const { return __x < __y; } };
template <class _RandomAccessIter, class _Distance, class _Tp, class _Compare>
void __fastcall __push_heap(_RandomAccessIter __first, _Distance __hole, _Distance __top, _Tp __val, _Compare __comp)
{
    for (_Distance __parent = (__hole - 1) / 2; __hole > __top && __comp(*(__first + __parent), __val); __parent = (__hole - 1) / 2) {
        *(__first + __hole) = *(__first + __parent);
        __hole = __parent;
    }
    *(__first + __hole) = __val;
}
template void __fastcall __push_heap(pair<long, unsigned long>*, int, int, pair<long, unsigned long>, less<pair<long, unsigned long> >);
}
