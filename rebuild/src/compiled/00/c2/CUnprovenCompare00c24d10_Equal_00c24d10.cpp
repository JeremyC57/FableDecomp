// Leaf: ?IsEqual@?$PKCTRKeyedList@VCPooledResource@@K$1??_9@$BA@AE@@UBEHPAVCPooledResource@@0@Z
// Retail 0x00C24D10. Descriptive keyed comparator, getter selected through the vcall thunk.
// 012b3bf8 and 012b3ec8 slot 0 perform equality of two stored keys. CSoundEventSet.h models 012b3ec8 as PKCTRList<CPooledResource>. Activate 00c26560 inserts into that set. Slot 0 of CPooledResource is GetIndexSlot at 00c26740.
#include "libpk/CPooledResource.h"

template <class T, class V, long* (T::*Getter)()>
class PKCTRKeyedList {
public:
    virtual int IsEqual(T* a, T* b) const;
};
template <class T, class V, long* (T::*Getter)()>
int PKCTRKeyedList<T, V, Getter>::IsEqual(T* a, T* b) const
{
    V x = static_cast<unsigned long>(*(a->*Getter)());
    V y = static_cast<unsigned long>(*(b->*Getter)());
    return x == y;
}
template class PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>;