// Leaf: ?Update@CGridCursor@@QAEXJ@Z
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursor.h"
static C2DVector GetHorizontalCell(const CVector3& cell)
{
    C2DVector xy = cell.GetXY();
    return xy;
}

void CGridCursor::Update(long force)
{
    if (RadiusDirty) {
        RadiusDirty = false;
        UpdateRadius();
    }
    CVector3 fraction;
    fraction.Coordinates.X = 0;
    fraction.Coordinates.Y = 0;
    fraction.Coordinates.Z = 0;
    CVector3 next = GetCell(&fraction);
    if (!Cells)
        return;
    if (!World->Disabled) {
        if (force || next.Coordinates != CellOrigin.Coordinates) {
            long rebuild = 0;
            if (force || !operator==(GetHorizontalCell(next), GetHorizontalCell(CellOrigin)))
                rebuild = 1;
            CellOrigin = next;
            UpdateCell(rebuild);
        }
    }
    PostFraction(&fraction);
}
