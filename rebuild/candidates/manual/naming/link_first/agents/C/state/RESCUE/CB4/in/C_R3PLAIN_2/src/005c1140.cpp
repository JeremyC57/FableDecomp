// class NInventory::CItem * __fastcall std::uninitialized_fill_n<class NInventory::CItem *, unsigned int, class NInventory::CItem>(class NInventory::CItem *, unsigned int, class NInventory::CItem const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C1140.
// Leaf: ??$uninitialized_fill_n@PAVCItem@NInventory@@IV12@@std@@YIPAVCItem@NInventory@@PAV12@IABV12@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_NINVENTORY_CITEM_QUESTFLAG
#include "engine/CItem.h"
namespace std {
struct __false_type { __false_type() { } };
template <class ForwardIter, class Size, class T>
ForwardIter __fastcall __uninitialized_fill_n(ForwardIter first, Size n, const T& x, const __false_type&);
template <class ForwardIter, class Size, class T>
ForwardIter __fastcall uninitialized_fill_n(ForwardIter first, Size n, const T& x)
{
    return __uninitialized_fill_n(first, n, x, __false_type());
}
}
template NInventory::CItem* __fastcall std::uninitialized_fill_n(NInventory::CItem*, unsigned int, const NInventory::CItem&);
