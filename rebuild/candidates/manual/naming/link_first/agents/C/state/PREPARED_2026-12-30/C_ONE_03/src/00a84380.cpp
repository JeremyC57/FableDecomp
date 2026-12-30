// void std::__final_insertion_sort<std::pair<long, CCountedPointer<CNavConnectorNode>> *, CKeyPairCompareLess<long, CCountedPointer<CNavConnectorNode>>>(std::pair<long, CCountedPointer<CNavConnectorNode>> *, std::pair<long, CCountedPointer<CNavConnectorNode>> *, CKeyPairCompareLess<long, CCountedPoint
// Leaf: ??$__final_insertion_sort@PAU?$pair@JV?$CCountedPointer@VCNavConnectorNode@@@@@std@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCNavConnectorNode@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCNavConnectorNode@@@@@0@0V?$CKeyPairCompareLess@JV?$CCountedPointer@VCNavConnectorNode@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A84380, oracle length 80 bytes.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }
#include "engine/CCountedPointer.h"
template <class K, class V> class CKeyPairCompareLess { };
class CNavConnectorNode;
typedef std::pair<long, CCountedPointer<CNavConnectorNode> > TElement;
namespace std {
template <class RandomAccessIter, class Compare>
void __fastcall __insertion_sort(RandomAccessIter first, RandomAccessIter last, Compare comp);                          // 0x00A83D20
template <class RandomAccessIter, class T, class Compare>
void __fastcall __unguarded_insertion_sort_aux(RandomAccessIter first, RandomAccessIter last, T*, Compare comp);        // 0x00A80FF0
template <class RandomAccessIter, class Compare>
void __fastcall __final_insertion_sort(RandomAccessIter first, RandomAccessIter last, Compare comp)
{
    if (last - first > 16) {
        __insertion_sort(first, first + 16, comp);
        __unguarded_insertion_sort_aux(first + 16, last, (TElement*)0, comp);
    }
    else
        __insertion_sort(first, last, comp);
}
}
template void __fastcall std::__final_insertion_sort(TElement*, TElement*, CKeyPairCompareLess<long, CCountedPointer<CNavConnectorNode> >);
