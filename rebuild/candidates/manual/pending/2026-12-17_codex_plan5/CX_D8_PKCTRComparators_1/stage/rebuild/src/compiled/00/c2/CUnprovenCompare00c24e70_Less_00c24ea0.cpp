// Leaf: ?IsLess@?$PKCTRKeyedList@VCSoundControl@@K$1??_9@$BA@AE@@UBEHPBVCSoundControl@@0@Z
// Retail 0x00C24EA0. Descriptive keyed comparator, getter selected through the vcall thunk.
// 012b3c40 and 012b3f10 slot 1 perform unsigned ordering of two stored keys. CSoundEventSet.h places 012b3f10 at +0xd8. Both CSoundEvent::Initialise 00c21c20 and CSoundEventGroup::Initialise 00c29f70 insert there. CSoundControl describes their shared GetIndexSlot protocol.
class CSoundControl {
public:
    virtual const unsigned long& GetIndexSlot() const;
};

template <class T, class V, const V& (T::*Getter)() const>
class PKCTRKeyedList {
public:
    virtual int IsEqual(const T* a, const T* b) const;     // slot 0 (family L118)
    virtual int IsLess(const T* a, const T* b) const;      // slot 1
};
template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsLess(const T* a, const T* b) const
{
    V x = (a->*Getter)();
    return x < (b->*Getter)();
}
template class PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>;