// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Leaf: ?IntersectsWith@C2DLineF@@QBE_NABVC2DBoxF@@@Z
// Port (NF534 P6, 2026-11-30): the row-local C2DLineF / C2DBoxF / C2DVector views move onto engine/C2DLineF.h + engine/C2DBoxF.h (the landed
//   sibling 0x00A57CC0's form and macro set, + FABLE_RETAIL_C2DLINEF_INTERSECTS_LINE for the line overload 0x00A56C80); self
//   ?IntersectsWith@C2DLineF@@QAEHPBVC2DBoxF@@@Z -> Ego_r / FableWin ?IntersectsWith@C2DLineF@@QBE_NABVC2DBoxF@@@Z (const, reference, bool).
#define FABLE_RETAIL_NAV_WIDTH_PASS30
#define FABLE_RETAIL_NAV_BOX_DISTANCE_PASS30
#define FABLE_RETAIL_C2DLINEF_INTERSECTS_LINE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#include "engine/C2DBoxF.h"
#include "engine/C2DLineF.h"

extern const float DELTA_NOTIONAL_ZERO;

bool C2DLineF::IntersectsWith(const C2DBoxF& box) const
{
    C2DVector point;
    C2DLineF bottom; bottom.Point1.X = box.TLX; bottom.Point1.Y = box.TLY; bottom.Point2.X = box.BRX; bottom.Point2.Y = box.TLY;
    C2DLineF right; right.Point1.X = box.BRX; right.Point1.Y = box.TLY; right.Point2.X = box.BRX; right.Point2.Y = box.BRY;
    C2DLineF top; top.Point1.X = box.TLX; top.Point1.Y = box.BRY; top.Point2.X = box.BRX; top.Point2.Y = box.BRY;
    C2DLineF left; left.Point1.X = box.TLX; left.Point1.Y = box.TLY; left.Point2.X = box.TLX; left.Point2.Y = box.BRY;
    if (IntersectsWith(bottom, point, DELTA_NOTIONAL_ZERO) ||
        IntersectsWith(right, point, DELTA_NOTIONAL_ZERO) ||
        IntersectsWith(top, point, DELTA_NOTIONAL_ZERO) ||
        IntersectsWith(left, point, DELTA_NOTIONAL_ZERO)) return true;
    return false;
}
