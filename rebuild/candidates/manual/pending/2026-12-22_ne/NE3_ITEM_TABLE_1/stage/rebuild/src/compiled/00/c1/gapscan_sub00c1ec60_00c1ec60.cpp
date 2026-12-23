// CItem::GetName() -- the name of an item without one: the empty string
// Leaf: ?GetName@CItem@@UAEABVCString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1EC60, 6 bytes. Slot 2 of the item tables 0x012B3420 to 0x012B3570.
// The named items (tables 0x012B3594 to 0x012B3600) answer the string they keep at +0x10 there. g_EmptyCString 0x0143BB3C is built by the initializer 0x01224B60.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

extern CString g_EmptyCString;

const CString& CItem::GetName()
{
    return g_EmptyCString;
}
