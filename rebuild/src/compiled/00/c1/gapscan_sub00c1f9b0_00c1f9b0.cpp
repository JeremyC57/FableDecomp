// CKeyedTableItem::GetKey() const -- the item's key, its field at +4
// Leaf: ?GetKey@CKeyedTableItem@@UBEABKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F9B0, 4 bytes. Slot 0 of vtable 0x012B3504, its only reference.
// Slots 0 and 1 have the same body. The dispatcher's two lists take one each as their getter (tables 0x012B1C40 and 0x012B1B78), so they are two functions, GetKey and GetHash (libpk/CItem.h).
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the self was ?GetKey@CKeyedTableItem@@UBEPBXXZ, read as one of two overloads of GetKey.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

const unsigned long& CKeyedTableItem::GetKey() const
{
    return reinterpret_cast<const unsigned long&>(m_key);
}
