// std::__unguarded_partition(pair* first, pair* last, pair pivot, CKeyPairCompareLess comp) -- (pair<long, CCountedPointer<CRegionConnectionNode> >) Hoare partition around the pivot's key: swap out-of-place pairs inward and return the split point
// Leaf: ??$__unguarded_partition@PAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@std@@U12@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCRegionConnectionNode@@@@@@@std@@YIPAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@0@PAU10@0U10@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCRegionConnectionNode@@@@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00828F60, 103 bytes, `__fastcall` (first in ecx, last in edx; the 12-byte pivot and the empty comparator on the stack, `ret 10h`), returns first in eax.
// Identity (proven): std::__unguarded_partition<pair<long, CCountedPointer<CRegionConnectionNode> >*, pair<...>, CKeyPairCompareLess<...> > (STLport 4.6 _algo.c; the PDB builds are Dinkumware); evidence: its only caller is the introsort loop 0x008297F0 (J055), called by sort 0x008298F0, the sort of CRegionConnectionGraph::GraphNodes (via CWorldMap::LoadRegionGraph 0x00506D40): CVectorMap<long, CCountedPointer<CRegionConnectionNode> > (J050 proves the element type from that sort's owner); it swaps through iter_swap 0x00827FD0 and drops its by-value pivot's counted pointer at the end
// Label: the manifest's "std_make_partial_heap_ContainmentVolume_v2" is invented (family J052: five byte-identical bodies, one per element type; retail has no identical-code folding).
// Callees: std::iter_swap<pair*, pair*>(a, b) 0x00827FD0 (__fastcall, out of line), the pivot's count-block DeleteFunc and operator delete 0x00BFE9BC (~pivot).
// Body: `for (;;) { while (__comp(*__first, __pivot)) ++__first; --__last; while (__comp(__pivot, *__last)) --__last;
//   if (!(__first < __last)) return __first; iter_swap(__first, __last); ++__first; }`, the signed key compare only, then ~pivot.
// Layout: pair<K, CCountedPointer<V> > is 12 bytes {first +0, second.Data +4, second.Info +8}; CCPPointerInfo {RefCount +0, DeleteFunc +4, Data +8}.
// Model: J050 (agent950's landed CCountedPointer, key-only CKeyPairCompareLess).
void __cdecl operator delete(void* p);                      // 0x00BFE9BC
#include "engine/CCountedPointer.h"
class CRegionConnectionNode;
namespace std {
template <class _T1, class _T2> struct pair {
    _T1 first;
    _T2 second;
};
}   // namespace std
template <class K, class V> class CKeyPairCompareLess {
public:
    bool operator()(const std::pair<K, V>& a, const std::pair<K, V>& b) const { return a.first < b.first; }
    bool operator()(const std::pair<K, V>& a, const K& key) const { return a.first < key; }
};
namespace std {
template <class T1> void __fastcall swap(T1 &, T1 &);   // 0x00827FD0
template <class _RandomAccessIter, class _Tp, class _Compare>
_RandomAccessIter __fastcall __unguarded_partition(_RandomAccessIter __first, _RandomAccessIter __last, _Tp __pivot, _Compare __comp)
{
    for (;;) {
        while (__comp(*__first, __pivot))
            ++__first;
        --__last;
        while (__comp(__pivot, *__last))
            --__last;
        if (!(__first < __last))
            return __first;
        std::swap< std::pair<long,CCountedPointer<CRegionConnectionNode> > >(*(std::pair<long,CCountedPointer<CRegionConnectionNode> >*)__first, *(std::pair<long,CCountedPointer<CRegionConnectionNode> >*)__last);
        ++__first;
    }
}
typedef pair<long, CCountedPointer<CRegionConnectionNode> > _Entry;
template _Entry* __fastcall __unguarded_partition<_Entry*, _Entry, CKeyPairCompareLess<long, CCountedPointer<CRegionConnectionNode> > >(_Entry*, _Entry*, _Entry, CKeyPairCompareLess<long, CCountedPointer<CRegionConnectionNode> >);
}   // namespace std