// CItemTable::CopyFrom(CItemTable& source) -- inserts every entry of the source at the same row and returns this table
// Leaf: ?CopyFrom@CItemTable@@QAEAAV1@AAV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34870, 114 bytes, `ret 4`. Caller: the clone path at 0x00C1F2FD.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

CItemTable& CItemTable::CopyFrom(CItemTable& source)
{
    for (unsigned long row = 0; row < source.GetRowCount(); ++row)
        for (unsigned long column = 0; column < source.GetColumnCount(row); ++column)
            Insert(row, source.GetAt(row, column));
    return *this;
}
