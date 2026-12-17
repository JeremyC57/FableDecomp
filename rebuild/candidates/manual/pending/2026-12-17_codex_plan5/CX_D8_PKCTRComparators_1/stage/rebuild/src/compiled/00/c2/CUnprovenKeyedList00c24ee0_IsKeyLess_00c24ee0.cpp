// Leaf: ?IsKeyLess@?$PKCTRKeyedList@VCSoundControl@@K$1??_9@$BA@AE@@UBEHPBKPAVCSoundControl@@@Z
// Retail 0x00C24EE0. Descriptive keyed comparator, getter selected through the vcall thunk.
// 012b3c40 and 012b3f10 slot 3 perform unsigned probe ordering against an item key. CSoundEventSet.h places 012b3f10 at +0xd8. Both CSoundEvent::Initialise 00c21c20 and CSoundEventGroup::Initialise 00c29f70 insert there. CSoundControl describes their shared GetIndexSlot protocol.
class CSoundControl {
public:
    virtual const unsigned long& GetIndexSlot() const;
};

template <class T, class K, const K& (T::*GetKeyFn)() const> class PKCTRKeyedList {
public:
    virtual int IsEqual(T* a, T* b) const;                  // 0x00C24E70
    virtual int IsLess(T* a, T* b) const;                   // 0x00C24EA0
    virtual int IsKeyEqual(const K* key, T* item) const;    // 0x00C24EC0
    virtual int IsKeyLess(const K* key, T* item) const;     // 0x00C24EE0
};

template <class T, class K, const K& (T::*GetKeyFn)() const>
int PKCTRKeyedList<T, K, GetKeyFn>::IsKeyLess(const K* key, T* item) const
{
    return *key < (item->*GetKeyFn)();
}

template class PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>;