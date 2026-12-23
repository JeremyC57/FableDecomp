#pragma optimize("s", on)
// std::__copy_backward_ptrs(CHeroMarriageInfo* first, CHeroMarriageInfo* last, CHeroMarriageInfo* result, const __false_type&)
// Leaf: ??$__copy_backward_ptrs@PAVCHeroMarriageInfo@@PAV1@@std@@YIPAVCHeroMarriageInfo@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057F97D, 21 bytes; calls std::__copy_backward<CHeroMarriageInfo*, CHeroMarriageInfo*, int> 0x0057F338.
#pragma optimize("y", off)              // frame pointer kept in this TU
class CHeroMarriageInfo;
#include "stlport/fable_containers.h"   // __false_type, random_access_iterator_tag
namespace std {
template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
_BidirectionalIter __fastcall __copy_backward(_RandomAccessIter __first, _RandomAccessIter __last, _BidirectionalIter __result,
                                              const random_access_iterator_tag&, _Distance*);   // 0x0057F338
template <class _BidirectionalIter1, class _BidirectionalIter2>
_BidirectionalIter2 __fastcall __copy_backward_ptrs(_BidirectionalIter1 __first, _BidirectionalIter1 __last,
                                                    _BidirectionalIter2 __result, const __false_type&)
{
    return __copy_backward(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
template CHeroMarriageInfo* __fastcall __copy_backward_ptrs<CHeroMarriageInfo*, CHeroMarriageInfo*>(CHeroMarriageInfo*, CHeroMarriageInfo*, CHeroMarriageInfo*, const __false_type&);
}
