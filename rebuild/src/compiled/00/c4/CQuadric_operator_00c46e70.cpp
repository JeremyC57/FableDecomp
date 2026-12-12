// AddCellOffset(CGridCellKey* destination, const CGridCellKey& origin, const C2DVector* offset) -- componentwise sum of the horizontal cell origin and a region offset, written to destination, which is returned
// Leaf: ?AddCellOffset@@YIPAUCGridCellKey@@PAU1@ABU1@PBVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C46E70, 24 bytes, __fastcall (destination in ecx, origin in edx, offset
//   on the stack), returns destination in eax, `ret 4`.
// Identity (descriptive, style): libpk has no PDB or RTTI; CGridCursor::UpdateCell 0x00C36EA0 builds each lookup key with
//   it. C32X s4ai: declaration from the shared libpk/CGridCursorOwners.h (was CQuadric_operator_add_eq, a propagated label).
// Shape: the Y sum is computed first and held while X is summed and stored, then Y is stored.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursorOwners.h"

CGridCellKey* __fastcall AddCellOffset(CGridCellKey* destination, const CGridCellKey& origin,
                              const C2DVector* offset)
{
    float y = origin.Y + offset->Y;
    float x = origin.X + offset->X;
    destination->X = x;
    destination->Y = y;
    return destination;
}
