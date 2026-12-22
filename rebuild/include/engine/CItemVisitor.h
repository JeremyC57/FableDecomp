#ifndef FABLE_ENGINE_CITEMVISITOR_H
#define FABLE_ENGINE_CITEMVISITOR_H
// CItemVisitor and the three visitors built on it (GEN5, 2026-12-22, kit GEN_HAND_2).
// DESCRIPTIVE libpk model: this part of the image has no PDB and no RTTI. The names are the landed ones of the Visit bodies and of the two functions
// that build the visitors on their stack; members and order come from the retail bytes.
//   vtable 0x012B260C  CItemVisitor           slot 0 _purecall, slot 1 the deleting destructor
//   vtable 0x012B2614  CCollectFreeMatchesA   slot 0 0x00C10150; built by 0x00C104F0
//   vtable 0x012B261C  CCollectFreeMatchesB   slot 0 0x00C10190; built by 0x00C104F0
//   vtable 0x012B2624  CCollectAllItems       slot 0 0x00C10720; built by 0x00C10400
// Destructors: the base's is inline and empty, the visitors' are implicit. Their out-of-line copies 0x00C10730, 0x00C10760 and 0x00C10770 store only the
// base vtable, and the two functions above emit the same pick-any copies.
struct CListItem;
struct CItemList;            // typed list, vtable 0x012B1B78
struct CVtable_012b1c40;     // typed list of the second item kind, vtable 0x012B1C40
struct CEvent_00c08940;

struct CItemVisitor {                           // vtable 0x012B260C
    virtual void Visit(CListItem* item) = 0;    // slot 0
    virtual ~CItemVisitor() { }                 // slot 1
};

struct CCollectAllItems : public CItemVisitor { // vtable 0x012B2624
    CItemList* m_pList;                         // +4
    CCollectAllItems(CItemList* list) : m_pList(list) { }
    virtual void Visit(CListItem* item);        // slot 0: 0x00C10720
};

struct CCollectFreeMatchesA : public CItemVisitor {   // vtable 0x012B2614
    CItemList* m_pList;                         // +4
    CEvent_00c08940* m_key;                     // +8
    CCollectFreeMatchesA(CItemList* list, CEvent_00c08940* key) : m_pList(list), m_key(key) { }
    virtual void Visit(CListItem* item);        // slot 0: 0x00C10150
};

struct CCollectFreeMatchesB : public CItemVisitor {   // vtable 0x012B261C
    CVtable_012b1c40* m_pList;                  // +4
    CEvent_00c08940* m_key;                     // +8
    CCollectFreeMatchesB(CVtable_012b1c40* list, CEvent_00c08940* key) : m_pList(list), m_key(key) { }
    virtual void Visit(CListItem* item);        // slot 0: 0x00C10190
};
#endif // FABLE_ENGINE_CITEMVISITOR_H
