// Leaf: ?IsKeyLess@?$PKCTRKeyedList@VCPooledResource@@K$1??_9@$BA@AE@@UBEHPBKPAVCPooledResource@@@Z
// Retail 0x00C24D80. Descriptive keyed comparator, getter selected through the vcall thunk.
// 012b3bf8 and 012b3ec8 slot 3 perform unsigned probe ordering against an item key. CSoundEventSet.h models 012b3ec8 as PKCTRList<CPooledResource>. Activate 00c26560 inserts into that set. Slot 0 of CPooledResource is GetIndexSlot at 00c26740.
#include "libpk/CPooledResource.h"

template <class T, class K, long* (T::*GetKeyFn)()> class PKCTRKeyedList {
public:
    virtual int IsEqual(T* a, T* b) const;                  // 0x00C24D10
    virtual int IsLess(T* a, T* b) const;                   // 0x00C24D40
    virtual int IsKeyEqual(const K* key, T* item) const;    // 0x00C24D60
    virtual int IsKeyLess(const K* key, T* item) const;     // 0x00C24D80
};

template <class T, class K, long* (T::*GetKeyFn)()>
int PKCTRKeyedList<T, K, GetKeyFn>::IsKeyLess(const K* key, T* item) const
{
    return *key < static_cast<unsigned long>(*(item->*GetKeyFn)());
}

template class PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>;