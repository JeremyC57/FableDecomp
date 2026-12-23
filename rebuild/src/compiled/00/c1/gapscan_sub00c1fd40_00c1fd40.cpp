// CNamedRowItem::GetName() -- the name the item keeps
// Leaf: ?GetName@CNamedRowItem@@UAEABVCString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FD40, 4 bytes. Slot 2 of vtable 0x012B3594, its only reference.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

const CString& CNamedRowItem::GetName()
{
    return m_name;
}
