// Leaf: ?IsLess@?$PKCTRKeyedList@UCListItem@@K$1??_9@$BA@AE@@UBEHPBUCListItem@@0@Z
// Retail 0x00C0A040. Descriptive keyed comparator, getter selected through the vcall thunk.
// 012b1c40 and 012b1d50 slot 1 perform unsigned ordering of two stored keys. Slots 11 to 15 also match PKCTRList<CListItem> at 012b1bc0. Constructor 00c0a6d0 builds this list alongside 012b1b78. This specialization uses getter slot 0 via 0043e420.
struct CListItem {
    virtual const unsigned long& GetKey() const;
    virtual const unsigned long& GetSecondaryKey() const;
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
template class PKCTRKeyedList<CListItem, unsigned long, &CListItem::GetKey>;