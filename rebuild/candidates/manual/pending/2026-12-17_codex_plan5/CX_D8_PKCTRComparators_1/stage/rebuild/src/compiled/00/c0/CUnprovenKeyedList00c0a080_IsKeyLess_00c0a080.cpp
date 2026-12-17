// Leaf: ?IsKeyLess@?$PKCTRKeyedList@UCListItem@@K$1??_9@$BA@AE@@UBEHPBKPAUCListItem@@@Z
// Retail 0x00C0A080. Descriptive keyed comparator, getter selected through the vcall thunk.
// 012b1c40 and 012b1d50 slot 3 perform unsigned probe ordering against an item key. Slots 11 to 15 also match PKCTRList<CListItem> at 012b1bc0. Constructor 00c0a6d0 builds this list alongside 012b1b78. This specialization uses getter slot 0 via 0043e420.
struct CListItem {
    virtual const unsigned long& GetKey() const;
    virtual const unsigned long& GetSecondaryKey() const;
};

template <class T, class K, const K& (T::*GetKeyFn)() const> class PKCTRKeyedList {
public:
    virtual int IsEqual(T* a, T* b) const;                  // 0x00C0A010
    virtual int IsLess(T* a, T* b) const;                   // 0x00C0A040
    virtual int IsKeyEqual(const K* key, T* item) const;    // 0x00C0A060
    virtual int IsKeyLess(const K* key, T* item) const;     // 0x00C0A080
};

template <class T, class K, const K& (T::*GetKeyFn)() const>
int PKCTRKeyedList<T, K, GetKeyFn>::IsKeyLess(const K* key, T* item) const
{
    return *key < (item->*GetKeyFn)();
}

template class PKCTRKeyedList<CListItem, unsigned long, &CListItem::GetKey>;