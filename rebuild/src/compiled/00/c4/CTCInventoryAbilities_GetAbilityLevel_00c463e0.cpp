// CRegionSnapshot::GetCellFlag(unsigned long index) const -- first word of the twelve-byte region entry `index`
// Leaf: ?GetCellFlag@CRegionSnapshot@@QBEJK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C463E0, 16 bytes:
//   mov eax,[esp+4]; mov ecx,[ecx+8]; lea eax,[eax+eax*2]; mov eax,[ecx+eax*4]; ret 4
// Identity (descriptive, style): libpk has no PDB or RTTI; CGridCursor::UpdateCell 0x00C36EA0 consults this word before
//   finishing a cell. C32X s4ai: class from the shared libpk/CGridCursor.h (was CTCInventoryAbilities::GetAbilityLevel, a
//   propagated label); the entry record is local (12 bytes: flag, offset).
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursor.h"

struct SRegionEntry {
    long Flag;                                  // +0x0
    C2DVector Offset;                           // +0x4
};

long CRegionSnapshot::GetCellFlag(unsigned long index) const
{
    return Entries[index].Flag;
}
