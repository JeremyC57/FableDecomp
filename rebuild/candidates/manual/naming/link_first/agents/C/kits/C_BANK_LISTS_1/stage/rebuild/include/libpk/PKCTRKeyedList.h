// PKCTRKeyedList<T, V, Getter> -- libpk's list ordered by a key: the abstract class between PKCTRList<T> and a concrete list that owns its container. It supplies the four item
// comparators (slots 0 to 3), TransferAllFrom (16) and FindByKey (17); V is the key type and Getter the item's method that returns it.
// Identity (descriptive; libpk has no PDB or RTTI): the template name and its parameters are those of the landed comparator rows (0x00C0A010, 0x00C09D20, 0x00C24D10). Read in retail for CSegment:
//   the tables 0x012B4788 (this class) and 0x012B47D0 (CSegmentList) hold the same functions in slots 0 to 3 and 16, and differ in slot 4, the deleting destructor (0x00C2DFC0 / 0x00C2E080).
#ifndef FABLE_LIBPK_PKCTRKEYEDLIST_H
#define FABLE_LIBPK_PKCTRKEYEDLIST_H
#include "libpk/PKCTRList.h"

template <class T, class V, const V& (T::*Getter)() const>
class PKCTRKeyedList : public PKCTRList<T> {
public:
    explicit PKCTRKeyedList(PKCContainer_00c17b70* impl) : PKCTRList<T>(impl) { }
#ifdef FABLE_RETAIL_PKCTRKEYEDLIST_DTOR
    virtual ~PKCTRKeyedList();                                          // out of line, as the deleting destructor calls it
#elif defined(FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE)
    virtual ~PKCTRKeyedList() { }                                       // kit NE3_ITEM_LISTS_1: written out; an undeclared one compiles to the same bytes (0x00C098C0)
#endif
    virtual int IsEqual(const void* a, const void* b) const;            // slot 0
    virtual int IsLess(const void* a, const void* b) const;             // slot 1
    virtual int IsKeyEqual(const void* key, const void* item) const;    // slot 2
    virtual int IsKeyLess(const void* key, const void* item) const;     // slot 3
    virtual void TransferAllFrom(PKCTRList<T>* source);                 // slot 16
    virtual T* FindByKey(const V& key);                                 // slot 17
};

#endif

#if defined(FABLE_RETAIL_PKCTRMULTIKEYEDLIST) && !defined(FABLE_LIBPK_PKCTRMULTIKEYEDLIST)     // a guard of its own: another header may have included this one without the opt-in
#define FABLE_LIBPK_PKCTRMULTIKEYEDLIST
// PKCTRMultiKeyedList<T, V, Getter> -- the keyed list that takes several items with one key: two items are the same only when they are one object (IsEqual compares the addresses) and
// items with one key are ordered by address (IsLess); the other four functions are those of PKCTRKeyedList. Descriptive, like PKCTRKeyedList: libpk has no PDB or RTTI. Read in retail for
// the drivers of a sound bank, keyed by their sample: tables 0x012B2488 (this class) and 0x012B2350 (CDriverList), comparators 0x00C0F660, 0x00C0F680, 0x00C0F6A0 and 0x00C0F6C0.
template <class T, class V, const V& (T::*Getter)() const>
class PKCTRMultiKeyedList : public PKCTRList<T> {
public:
    explicit PKCTRMultiKeyedList(PKCContainer_00c17b70* impl) : PKCTRList<T>(impl) { }
    virtual ~PKCTRMultiKeyedList() { }
    virtual int IsEqual(const void* a, const void* b) const;            // slot 0
    virtual int IsLess(const void* a, const void* b) const;             // slot 1
    virtual int IsKeyEqual(const void* key, const void* item) const;    // slot 2
    virtual int IsKeyLess(const void* key, const void* item) const;     // slot 3
    virtual void TransferAllFrom(PKCTRList<T>* source);                 // slot 16
    virtual T* FindByKey(const V& key);                                 // slot 17: the first item found with the key
};
#endif
