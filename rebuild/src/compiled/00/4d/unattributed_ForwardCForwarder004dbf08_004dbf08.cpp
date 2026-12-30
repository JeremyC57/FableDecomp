// std::__copy_backward_ptrs<std::pair<CCharString, CTCBase::CRegisteredTCInfo>*, std::pair<CCharString, CTCBase::CRegisteredTCInfo>*>(first, last, result, const __false_type&) -- STLport 4.6 _algobase.h: passes the range on to __copy_backward (0x004DA738)
// Leaf: ??$__copy_backward_ptrs@PAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DBF08, 21 bytes, `ret 8`: first in ecx, last in edx, result and the unread type tag on the stack. No call names it.
// Identity: __copy_backward takes the same three iterators and the element type is the one of that home. Of the two rows of this shape (0x004DBF08, 0x004DD860) this one comes first, as __copy_backward_ptrs comes before __copy_backward_aux, which needs it.
#pragma optimize("s", on)
#pragma optimize("y", off)              // frame pointer kept in this TU
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTCBase.h"
typedef std::pair<CCharString, CTCBase::CRegisteredTCInfo> CEntry;
namespace std {
template <class RandomAccessIter, class BidirectionalIter, class Distance>
BidirectionalIter __fastcall __copy_backward(RandomAccessIter first, RandomAccessIter last, BidirectionalIter result, const random_access_iterator_tag&, Distance*);   // 0x004DA738
template <class Iter1, class Iter2>
Iter2 __fastcall __copy_backward_ptrs(Iter1 first, Iter1 last, Iter2 result, const __false_type&)
{
    return __copy_backward(first, last, result, random_access_iterator_tag(), (int*)0);
}
template CEntry* __fastcall __copy_backward_ptrs(CEntry*, CEntry*, CEntry*, const __false_type&);
}
