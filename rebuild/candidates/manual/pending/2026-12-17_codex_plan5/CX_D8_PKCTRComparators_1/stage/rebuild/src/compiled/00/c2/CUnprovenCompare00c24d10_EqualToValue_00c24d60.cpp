// Leaf: ?IsKeyEqual@?$PKCTRKeyedList@VCPooledResource@@K$1??_9@$BA@AE@@UBEHABKPAVCPooledResource@@@Z
// Retail 0x00C24D60. Descriptive keyed comparator, getter selected through the vcall thunk.
// 012b3bf8 and 012b3ec8 slot 2 perform probe equality against an item key. CSoundEventSet.h models 012b3ec8 as PKCTRList<CPooledResource>. Activate 00c26560 inserts into that set. Slot 0 of CPooledResource is GetIndexSlot at 00c26740.
#include "libpk/CPooledResource.h"

template <class T, class V, long* (T::*Getter)()>
class PKCTRKeyedList {
public:
    virtual int IsEqual(T* a, T* b) const;     // slot 0 (family L118)
    virtual int IsLess(T* a, T* b) const;      // slot 1 (family L119)
    virtual int IsKeyEqual(const V& value, T* b) const;   // slot 2
};
template <class T, class V, long* (T::*Getter)()>
int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const V& value, T* b) const
{
    return value == static_cast<unsigned long>(*(b->*Getter)());
}
template class PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>;