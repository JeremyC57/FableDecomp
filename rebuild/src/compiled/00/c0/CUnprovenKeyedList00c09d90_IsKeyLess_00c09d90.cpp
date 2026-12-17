// Leaf: ?IsKeyLess@?$PKCTRKeyedList@UCListItem@@K$1??_9@$B3AE@@UBEHPBKPAUCListItem@@@Z
// Retail 0x00C09D90. Descriptive keyed comparator, getter selected through the vcall thunk.
// 012b1b78 and 012b1d98 slot 3 perform unsigned probe ordering against an item key. Slots 11 to 15 match PKCTRList<CListItem> at 012b1bc0. CItemDispatcher::RunAllItems 00c10400 builds this list. The key getter is virtual slot 1 via 0043e430.
struct CListItem {
    virtual const unsigned long& GetKey() const;
    virtual const unsigned long& GetSecondaryKey() const;
};

template <class T, class K, const K& (T::*GetKeyFn)() const> class PKCTRKeyedList {
public:
    virtual int IsEqual(T* a, T* b) const;                  // 0x00C09D20
    virtual int IsLess(T* a, T* b) const;                   // 0x00C09D50
    virtual int IsKeyEqual(const K* key, T* item) const;    // 0x00C09D70
    virtual int IsKeyLess(const K* key, T* item) const;     // 0x00C09D90
};

template <class T, class K, const K& (T::*GetKeyFn)() const>
int PKCTRKeyedList<T, K, GetKeyFn>::IsKeyLess(const K* key, T* item) const
{
    return *key < (item->*GetKeyFn)();
}

template class PKCTRKeyedList<CListItem, unsigned long, &CListItem::GetSecondaryKey>;