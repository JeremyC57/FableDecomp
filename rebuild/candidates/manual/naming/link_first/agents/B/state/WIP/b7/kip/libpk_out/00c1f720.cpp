// CKeyedItem::CKeyedItem(long key) -- the item with a long key: vtable, the key at +0x4, its one-entry table at +0x8 default-constructed
// Leaf: ??0CKeyedItem@@QAE@J@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F720, 78 bytes (`ret 4`), EH-framed.
// Identity: it installs vtable 0x012B3498, the class of the landed CKeyedItem::Validate / Attach / Detach (0x00C1F7B0, 0x00C1F7C0,
//   0x00C1F7D0); landed CItemAction 0x00C1EE60 calls it as CKeyedItem(long). Twin of CHashedItem::CHashedItem 0x00C1F640.
//   Descriptive (libpk, no PDB or RTTI).
// The item root has an empty inline destructor: no code, but EH state 0 once it is constructed.
struct CItem {
    virtual void v00();
    CItem() { }
    ~CItem() { }
};

#include "libpk/CItemTable.h"   // CSingleItemTable: constructor 0x00C35170

struct CKeyedItem : CItem {
    long m_key;                            // +0x4
    CSingleItemTable m_table;              // +0x8
    virtual void v00();
    CKeyedItem(long key);
};

CKeyedItem::CKeyedItem(long key)
    : CItem()
    , m_key(key)
    , m_table()
{
}
