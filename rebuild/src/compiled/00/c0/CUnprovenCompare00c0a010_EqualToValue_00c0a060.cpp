// Leaf: ?IsKeyEqual@?$PKCTRKeyedList@UCListItem@@K$1??_9@$BA@AE@@UBEHABKPBUCListItem@@@Z
// Retail 0x00C0A060. Descriptive keyed comparator, getter selected through the vcall thunk.
// 012b1c40 and 012b1d50 slot 2 perform probe equality against an item key. Slots 11 to 15 also match PKCTRList<CListItem> at 012b1bc0. Constructor 00c0a6d0 builds this list alongside 012b1b78. This specialization uses getter slot 0 via 0043e420.
struct CListItem {
    virtual const unsigned long& GetKey() const;
    virtual const unsigned long& GetSecondaryKey() const;
};

template <class T, class V, const V& (T::*Getter)() const>
class PKCTRKeyedList {
public:
    virtual int IsEqual(const T* a, const T* b) const;     // slot 0 (family L118)
    virtual int IsLess(const T* a, const T* b) const;      // slot 1 (family L119)
    virtual int IsKeyEqual(const V& value, const T* b) const;   // slot 2
};
template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const V& value, const T* b) const
{
    return value == (b->*Getter)();
}
template class PKCTRKeyedList<CListItem, unsigned long, &CListItem::GetKey>;