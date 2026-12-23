// CNamedTableItem::GetName() -- the name the item keeps
// Leaf: ?GetName@CNamedTableItem@@UAEABVCString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FE80, 4 bytes. Slot 2 of vtable 0x012B35DC, its only reference.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

const CString& CNamedTableItem::GetName()
{
    return m_name;
}
