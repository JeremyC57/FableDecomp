// Leaf: ?IsKeyEqual@?$PKCTRKeyedList@UCListItem@@K$1??_9@$B3AE@@UBEHABKPBUCListItem@@@Z
// Retail 0x00C09D70. Descriptive keyed comparator, getter selected through the vcall thunk.
// 012b1b78 and 012b1d98 slot 2 perform probe equality against an item key. Slots 11 to 15 match PKCTRList<CListItem> at 012b1bc0. CItemDispatcher::RunAllItems 00c10400 builds this list. The key getter is virtual slot 1 via 0043e430.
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
template class PKCTRKeyedList<CListItem, unsigned long, &CListItem::GetSecondaryKey>;