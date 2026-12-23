// PKCTRArray::Reserve(long count) -- makes room for count items in all; grows by what is missing
// Leaf: ?Reserve@PKCTRArray@@UAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C32B80, 25 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. slot 4 of the table 0x012B4E80, that of libpk/PKCTRArray.h (its functions log as ".\\PKCTRArray.cpp").
// Naming (kit NE3_CONTAINERS_1, 2026-12-23): it stood as CUserProfileManager::CaptureBackBufferForUIBackgroundIfNonExistant, a propagated label.
// Shape: the compare is unsigned; ResizeAllocation 0x00C32950 is reached by a tail jump.
#include "libpk/PKCTRArray.h"

void PKCTRArray::Reserve(long count)
{
    if ((unsigned long)count <= Capacity)
        return;
    ResizeAllocation(count - Capacity);
}
