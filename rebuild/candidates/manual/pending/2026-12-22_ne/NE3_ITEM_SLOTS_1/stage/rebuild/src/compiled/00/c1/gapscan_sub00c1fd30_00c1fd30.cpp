// CNamedRowItem::GetKeyType() -- the kind of key: 3, a name
// Leaf: ?GetKeyType@CNamedRowItem@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FD30, 6 bytes. Slot 4 of vtable 0x012B3594, its only reference.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

unsigned long CNamedRowItem::GetKeyType()
{
    return 3;
}
