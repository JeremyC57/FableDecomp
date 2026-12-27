// CTCGatherPointRadialArea::IsPointInside(const C3DVector&) const -- is the point nearer to the thing than GatherRadius, seen from above
// Leaf: ?IsPointInside@CTCGatherPointRadialArea@@MBE_NABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FFD60, slot 28 of the class table 0x012422E4.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCGatherPointRadialArea.h"

bool CTCGatherPointRadialArea::IsPointInside(const C3DVector& point) const
{
    CThing* owner = ParentThing;
    float radius = GatherRadius;
    const C3DVector& centre = owner->GetPos();
    float dx = point.X - centre.X;
    float dy = point.Y - centre.Y;
    return dx * dx + dy * dy < radius * radius;
}
