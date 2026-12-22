// CListItem, its claim source, and the two item lists over it.
// Identity (descriptive; libpk has no PDB or RTTI). CListItem: the item type of the landed members of the tables 0x012B1B78 and 0x012B1C40. CItemList is the landed class name of 0x00C09B70 and
//   0x00C0A610 (table 0x012B1B78); the table 0x012B1C40 is its sister, ordered by the item's other key. CClaimSource: what slot 5 of the item returns; its slots are read from
//   0x00C1EC70 (8, 10), 0x00C1ECF0 (4, 5, 6) and the visitors 0x00C10150 / 0x00C10190 (5).
#ifndef FABLE_LIBPK_CITEMLIST_H
#define FABLE_LIBPK_CITEMLIST_H
#include "libpk/PKCTRList.h"

struct CClaimSource {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual unsigned long GetCount(unsigned long group);            // slot 4 (+0x10): entries of one group
    virtual unsigned long GetGroupCount();                          // slot 5 (+0x14)
    virtual long GetAt(unsigned long group, unsigned long index);   // slot 6 (+0x18)
    virtual void Slot7();
    virtual void Process(long first, long second);                  // slot 8 (+0x20)
    virtual void Slot9();
    virtual long FindNext(long key, long* first, long* second);     // slot 10 (+0x28)
};

struct CListItem {
    virtual const unsigned long& GetKey() const;            // slot 0
    virtual const unsigned long& GetSecondaryKey() const;   // slot 1
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual CClaimSource* GetClaimSource();                 // slot 5 (+0x14)
    virtual void Slot6();
    virtual void SetHandler(void* handler);                 // slot 7 (+0x1c)
    virtual void Notify(long value);                        // slot 8 (+0x20)
    long MatchesKey(long key);                              // 0x00C1EC70
    long ContainsValue(long value);                         // 0x00C1ECF0
};

struct CItemList : public PKCTRList<CListItem> { };         // table 0x012B1B78
struct CVtable_012b1c40 : public PKCTRList<CListItem> { };  // table 0x012B1C40
#endif
