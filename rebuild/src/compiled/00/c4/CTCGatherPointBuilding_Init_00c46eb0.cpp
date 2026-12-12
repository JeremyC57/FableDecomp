// CGridCellKey::GetPositionImpl() const -- the cell key's horizontal coordinates as a three-coordinate position (x, y, 0), returned by value
// Leaf: ?GetPositionImpl@CGridCellKey@@QBE?AVC3DVector@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C46EB0, 24 bytes, thiscall, hidden result pointer, `ret 4`.
// Identity (descriptive, style): libpk has no PDB or RTTI; CGridCursor::UpdateCell 0x00C36EA0 turns the resolved cell key
//   into the track position through the header's inline GetPosition. C32X s4ai: declaration from the shared
//   libpk/CGridCursorOwners.h (was CTCGatherPointBuilding::Init, a propagated label).
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursorOwners.h"

C3DVector CGridCellKey::GetPositionImpl() const
{
    return C3DVector(X, Y, 0.0f);
}
