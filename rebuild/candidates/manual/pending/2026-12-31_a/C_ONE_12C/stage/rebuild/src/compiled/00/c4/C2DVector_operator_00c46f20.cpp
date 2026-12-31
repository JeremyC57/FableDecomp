// ScaleCellOffset(C2DVector* destination, const C2DVector* source, float scale) -- the scaled vector, written to the destination, which is returned
// Leaf: ?ScaleCellOffset@@YIPAVC2DVector@@PAV1@PBV1@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46F20, fastcall, `ret 4`.
// Descriptive name (libpk is in no PDB): in the form of its neighbour AddCellOffset 0x00C46E70, beside which CRegionCollector::Visit 0x00C466F0 calls it.
//   It was C2DVector_operator_mul_assign, which it is not: the source is a parameter of its own and stays as it is.
// Shape: Y is computed before X is stored, so source and destination may be the same vector.
#define FABLE_RETAIL_CGRIDCURSOR_SCALECELLOFFSET
#include "libpk/CGridCursorOwners.h"

C2DVector* __fastcall ScaleCellOffset(C2DVector* destination, const C2DVector* source, float scale)
{
    float y = scale * source->Y;
    destination->X = scale * source->X;
    destination->Y = y;
    return destination;
}
