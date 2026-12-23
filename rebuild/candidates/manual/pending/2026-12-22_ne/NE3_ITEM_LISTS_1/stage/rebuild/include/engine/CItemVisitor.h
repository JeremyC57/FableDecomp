#ifndef FABLE_ENGINE_CITEMVISITOR_H
#define FABLE_ENGINE_CITEMVISITOR_H
// CItemVisitor and the five visitors built on it (GEN5, 2026-12-22, kit GEN_HAND_2; the two that validate: kit NE3_VALIDATE_ITEMS_1).
// DESCRIPTIVE libpk model: this part of the image has no PDB and no RTTI. The names are the landed ones of the Visit bodies and of the two functions
// that build the visitors on their stack; members and order come from the retail bytes.
//   vtable 0x012B260C  CItemVisitor           slot 0 _purecall, slot 1 the deleting destructor
//   vtable 0x012B2614  CCollectFreeMatchesA   slot 0 0x00C10150; built by CItemDispatcher::ReleaseBank 0x00C104F0
//   vtable 0x012B261C  CCollectFreeMatchesB   slot 0 0x00C10190; built by 0x00C104F0
//   vtable 0x012B2624  CCollectAllItems       slot 0 0x00C10720; built by 0x00C10400
//   vtable 0x012B262C  CValidateKeyedItems    slot 0 0x00C10790; built by 0x00C102B0
//   vtable 0x012B2634  CValidateHashedItems   slot 0 0x00C107C0; built by 0x00C102B0
// Destructors: written out, inline and empty (those of CCollectFreeMatchesA and B since kit NE3_ITEM_LISTS_1). The out-of-line
// copies 0x00C10730, 0x00C10760, 0x00C10770, 0x00C107A0 and 0x00C107D0 store only the base vtable, and the functions above emit the same pick-any copies.
struct CItem;
struct CItemList;            // the list by the hash, vtable 0x012B1B78 (both in libpk/CItem.h)
struct CItemKeyList;         // the list by the item's key, vtable 0x012B1C40
class CStreamSoundBank;

struct CItemVisitor {                           // vtable 0x012B260C
    virtual void Visit(CItem* item) = 0;    // slot 0
    virtual ~CItemVisitor() { }                 // slot 1
};

struct CCollectAllItems : public CItemVisitor { // vtable 0x012B2624
    CItemList* m_pList;                         // +4
    CCollectAllItems(CItemList* list) : m_pList(list) { }
    virtual void Visit(CItem* item);        // slot 0: 0x00C10720
    virtual ~CCollectAllItems() { }             // slot 1: 0x00C10860; the destructor alone 0x00C10770
};

struct CCollectFreeMatchesA : public CItemVisitor {   // vtable 0x012B2614
    CItemList* m_pList;                         // +4
    CStreamSoundBank* m_pBank;                     // +8
    CCollectFreeMatchesA(CItemList* list, CStreamSoundBank* bank) : m_pList(list), m_pBank(bank) { }
    virtual void Visit(CItem* item);        // slot 0: 0x00C10150
    virtual ~CCollectFreeMatchesA() { }         // slot 1: 0x00C10820; the destructor alone 0x00C10730
};

struct CCollectFreeMatchesB : public CItemVisitor {   // vtable 0x012B261C
    CItemKeyList* m_pList;                  // +4
    CStreamSoundBank* m_pBank;                     // +8
    CCollectFreeMatchesB(CItemKeyList* list, CStreamSoundBank* bank) : m_pList(list), m_pBank(bank) { }
    virtual void Visit(CItem* item);        // slot 0: 0x00C10190
    virtual ~CCollectFreeMatchesB() { }         // slot 1: 0x00C10840; the destructor alone 0x00C10760
};

#ifdef FABLE_RETAIL_CITEMVISITOR_VALIDATE       // opt-in (kit NE3_VALIDATE_ITEMS_1): 0x00C102B0 and the rows of its two visitors
struct CValidateKeyedItems : public CItemVisitor {    // vtable 0x012B262C, no members
    CValidateKeyedItems() { }
    virtual void Visit(CItem* item);        // slot 0: 0x00C10790
    virtual ~CValidateKeyedItems() { }          // slot 1: 0x00C107E0; the destructor alone 0x00C107A0
};

struct CValidateHashedItems : public CItemVisitor {   // vtable 0x012B2634, no members
    CValidateHashedItems() { }
    virtual void Visit(CItem* item);        // slot 0: 0x00C107C0
    virtual ~CValidateHashedItems() { }         // slot 1: 0x00C10800; the destructor alone 0x00C107D0
};
#endif
#endif // FABLE_ENGINE_CITEMVISITOR_H
