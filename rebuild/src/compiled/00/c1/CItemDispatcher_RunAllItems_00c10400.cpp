// CItemDispatcher::RunAllItems() -- collect every item of the container at +0x10 into a local typed list (stack visitor through the container's enumerate slot), then drain the list: unlink the first item and run a stack {dispatcher, item} action on it until the list is empty
// Flags: /EHsc
// Leaf: ?RunAllItems@CItemDispatcher@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C10400, 228 bytes (`ret`). Built under /EHsc. Descriptive names (no PDB covers
//   this library): the manifest's "Combat_InitializeStrafeDef" is propagated. No code xrefs. Sibling of 0x00C104F0
//   (the handler the landed CEventQueue_00c08940::Process calls at +0x3c), which drains the same local list type with
//   the key-matching visitors 0x012B2614 / 0x012B261C.
// Callees: the typed list's impl constructor @ 0x00C185B0 (argument 1) and destructor @ 0x00C17B10, the container's
//   Enumerate (slot 10, +0x28), the impl's Remove(owner, item) (slot 6, +0x18) and GetFirst (slot 11, +0x2c) through
//   the list's inlined forwarders (out of line: 0x00C09C00 / 0x00C09C40), CItemAction::CItemAction @ 0x00C1EE00 and
//   CItemAction::Run @ 0x00C1F480.
// Vtables: the local list 0x012B1B78 (base 0x012B1AB0, dead in both directions), the collect-all visitor 0x012B2624
//   (Visit 0x00C10720 = m_pList->Add(item); out-of-line ctor 0x00C10700) over the visitor base 0x012B260C.
// Shape: the 8-byte action whose address is taken inside the loop gives the `and esp,-8` aligned frame.
// The member at +8 is built on libpk/PKCTRMorphable.h (constructor 0x00C185B0 and destructor 0x00C17B10) since kit NE3_MORPHABLE_1, 2026-12-23; a local model stood here under the name CListImpl.
#define FABLE_RETAIL_LIBPK_CONTAINER_INTERFACE_ONLY
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#include "libpk/PKCTRMorphable.h"

struct CListItem;

struct CTypedListBase {                         // vtable 0x012B1AB0
    virtual void Slot0();
    PKCTRMorphable* m_pImpl;                         // +0x4
    CTypedListBase(PKCTRMorphable* impl) : m_pImpl(impl) { }
    ~CTypedListBase() { }
};

struct CItemList : public CTypedListBase {      // vtable 0x012B1B78
    PKCTRMorphable m_impl;                           // +0x8
    virtual void Slot0();
    CItemList(long mode) : CTypedListBase(&m_impl), m_impl(mode) { }
    ~CItemList() { }
    void Remove(CListItem* item) { m_pImpl->Remove(this, item); }
    CListItem* GetFirst() { return static_cast<CListItem*>(m_pImpl->GetFirst()); }
};

#include "engine/CItemVisitor.h"   // CItemVisitor and its three visitors (descriptive libpk model)

struct CItemContainer {                         // typed container at +0x10
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void Enumerate(CItemVisitor* visitor);         // slot 10 (+0x28)
};

struct CItemDispatcher;

struct CItemAction {                            // 8-byte {dispatcher, item} stack object
    CItemDispatcher* m_pDispatcher;
    CListItem* m_pItem;
    CItemAction(CItemDispatcher* dispatcher, CListItem* item);   // 0x00C1EE00
    void Run();                                 // 0x00C1F480
};

struct CItemDispatcher {
    unsigned char _pad00[0x10];
    CItemContainer m_items;                     // +0x10
    void RunAllItems();
};

void CItemDispatcher::RunAllItems()
{
    CItemList list(1);
    CCollectAllItems visitor(&list);
    m_items.Enumerate(&visitor);
    CListItem* item = list.GetFirst();
    while (item) {
        list.Remove(item);
        CItemAction action(this, item);
        action.Run();
        item = list.GetFirst();
    }
}