// CItemTable::Validate() -- walks every entry; the check itself is compiled out of the release build
// Leaf: ?Validate@CItemTable@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C348F0, 61 bytes. Slot 9 of table 0x012B3444, inherited by the four table classes.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

void CItemTable::Validate()
{
    for (unsigned long row = 0; row < GetRowCount(); ++row)
        for (unsigned long column = 0; column < GetColumnCount(row); ++column) {
        }
}
