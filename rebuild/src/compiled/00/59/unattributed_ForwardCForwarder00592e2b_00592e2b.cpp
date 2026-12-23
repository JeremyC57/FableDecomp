#pragma optimize("s", on)
// std::__copy_backward_ptrs(CFadeInFadeOutBase* first, CFadeInFadeOutBase* last, CFadeInFadeOutBase* result, const __false_type&)
// Leaf: ??$__copy_backward_ptrs@PAVCFadeInFadeOutBase@@PAV1@@std@@YIPAVCFadeInFadeOutBase@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00592E2B, 21 bytes; calls std::__copy_backward<CFadeInFadeOutBase*, CFadeInFadeOutBase*, int> 0x005927AB.
#pragma optimize("y", off)              // frame pointer kept in this TU
class CFadeInFadeOutBase;
#include "stlport/fable_containers.h"   // __false_type, random_access_iterator_tag
namespace std {
template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
_BidirectionalIter __fastcall __copy_backward(_RandomAccessIter __first, _RandomAccessIter __last, _BidirectionalIter __result,
                                              const random_access_iterator_tag&, _Distance*);   // 0x005927AB
template <class _BidirectionalIter1, class _BidirectionalIter2>
_BidirectionalIter2 __fastcall __copy_backward_ptrs(_BidirectionalIter1 __first, _BidirectionalIter1 __last,
                                                    _BidirectionalIter2 __result, const __false_type&)
{
    return __copy_backward(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
template CFadeInFadeOutBase* __fastcall __copy_backward_ptrs<CFadeInFadeOutBase*, CFadeInFadeOutBase*>(CFadeInFadeOutBase*, CFadeInFadeOutBase*, CFadeInFadeOutBase*, const __false_type&);
}
