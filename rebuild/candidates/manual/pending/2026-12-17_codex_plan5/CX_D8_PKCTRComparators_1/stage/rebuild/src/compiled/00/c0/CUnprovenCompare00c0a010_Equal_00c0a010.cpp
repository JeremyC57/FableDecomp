// Leaf: ?IsEqual@?$PKCTRKeyedList@UCListItem@@K$1??_9@$BA@AE@@UBEHPBUCListItem@@0@Z
// Retail 0x00C0A010. Descriptive keyed comparator, getter selected through the vcall thunk.
// 012b1c40 and 012b1d50 slot 0 perform equality of two stored keys. Slots 11 to 15 also match PKCTRList<CListItem> at 012b1bc0. Constructor 00c0a6d0 builds this list alongside 012b1b78. This specialization uses getter slot 0 via 0043e420.
struct CListItem {
    virtual const unsigned long& GetKey() const;
    virtual const unsigned long& GetSecondaryKey() const;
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
template class PKCTRKeyedList<CListItem, unsigned long, &CListItem::GetKey>;