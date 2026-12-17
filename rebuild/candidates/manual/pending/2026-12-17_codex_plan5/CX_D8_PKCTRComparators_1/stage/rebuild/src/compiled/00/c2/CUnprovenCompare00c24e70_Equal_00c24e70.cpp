// Leaf: ?IsEqual@?$PKCTRKeyedList@VCSoundControl@@K$1??_9@$BA@AE@@UBEHPBVCSoundControl@@0@Z
// Retail 0x00C24E70. Descriptive keyed comparator, getter selected through the vcall thunk.
// 012b3c40 and 012b3f10 slot 0 perform equality of two stored keys. CSoundEventSet.h places 012b3f10 at +0xd8. Both CSoundEvent::Initialise 00c21c20 and CSoundEventGroup::Initialise 00c29f70 insert there. CSoundControl describes their shared GetIndexSlot protocol.
class CSoundControl {
public:
    virtual const unsigned long& GetIndexSlot() const;
};

template <class T, class V, const V& (T::*Getter)() const>
class PKCTRKeyedList {
public:
    virtual int IsEqual(const T* a, const T* b) const;
};
template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsEqual(const T* a, const T* b) const
{
    V x = (a->*Getter)();
    V y = (b->*Getter)();
    return x == y;
}
template class PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>;