// CNamedTableItem::GetKeyType() -- the kind of key: 3, a name
// Leaf: ?GetKeyType@CNamedTableItem@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FE70, 6 bytes. Slot 4 of vtable 0x012B35DC, its only reference.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

unsigned long CNamedTableItem::GetKeyType()
{
    return 3;
}
