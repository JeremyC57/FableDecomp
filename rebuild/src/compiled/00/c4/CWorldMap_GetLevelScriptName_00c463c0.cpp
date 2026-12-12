// CRegionSnapshot::GetCellOffset(unsigned long index) const -- address of the two-coordinate offset at +0x4 of the twelve-byte region entry `index`
// Leaf: ?GetCellOffset@CRegionSnapshot@@QBEPBVC2DVector@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C463C0, 17 bytes, thiscall, `ret 4`.
// Identity (descriptive, style): libpk has no PDB or RTTI; CGridCursor::UpdateCell 0x00C36EA0 adds this offset to the cell
//   origin (0x00C46E70). C32X s4ai: class from the shared libpk/CGridCursor.h; the entry record is local (12 bytes:
//   flag, offset).
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursor.h"

struct SRegionEntry {
    long Flag;                                  // +0x0
    C2DVector Offset;                           // +0x4
};

const C2DVector* CRegionSnapshot::GetCellOffset(unsigned long index) const
{
    return &Entries[index].Offset;
}
