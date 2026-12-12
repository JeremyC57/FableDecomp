// CRegionSnapshot::GetCount() const -- returns the region entry count at +0x4
// Leaf: ?GetCount@CRegionSnapshot@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C463B0, 4 bytes: mov eax,[ecx+4] ; ret
// Identity (descriptive, style): libpk has no PDB or RTTI; CGridCursor::UpdateCell 0x00C36EA0 reads the count through this
//   leaf and the constructor 0x00C46400 stores it at +4. C32X s4ai: class from the shared libpk/CGridCursor.h (was
//   DrawGetEnvironment, a propagated label).
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursor.h"

unsigned long CRegionSnapshot::GetCount() const
{
    return Count;
}
