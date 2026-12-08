// 00a577b0 C2DLineF::ContainedBy
// Flags: /O2 /Oy /W3
// Leaf: ?ContainedBy@C2DLineF@@QBE_NABVC2DBoxF@@@Z
// Ego_r.pdb ?ContainedBy@C2DLineF@@QBE_NABVC2DBoxF@@@Z (0x00BAF7C0) and FableWin.pdb (0x0324DB30): retail lib_line.obj order puts it
// between GetSquaredDist 0x00A57770 and IsWithinDist 0x00A57A40. True when either end point is inside the box (not on the left of
// any of the four clockwise edges). OnLeft (0x00A56FF0, Ego_r + FableWin) is out of line in retail but its body is visible in
// lib_line.cpp, so VC inlines the first three calls; spelt with the C2DVector operators so both the inlined copies and this TU's out-of-line copy equal retail (R3: a second strong
// copy of 0x00A56FF0, as B's 0x00A57030; the landed 0x00A56FF0 / 0x00A57030 spelling schedules the second inlined copy's fmul pair
// differently here). The four edges use FableWin's ??0C2DLineF@@QAE@MMMM@Z (opt-in FABLE_RETAIL_C2DLINEF_FLOAT_CTOR).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_NAV_BOX_DISTANCE_PASS30
#define FABLE_RETAIL_C2DLINEF_INTERSECTS2D
#define FABLE_RETAIL_C2DLINEF_FLOAT_CTOR
#include "engine/C2DBoxF.h"
#include "engine/C2DLineF.h"
bool C2DLineF::OnLeft(const C2DVector& pos) const
{
    C2DVector dir = Point2 - Point1;
    C2DVector normal(-dir.Y, dir.X);
    C2DVector rel = pos - Point1;
    return normal.Dot(rel) > 0.0f ? true : false;
}

bool C2DLineF::ContainedBy(const C2DBoxF& box) const
{
    C2DLineF top(box.TLX, box.TLY, box.BRX, box.TLY);
    C2DLineF right(box.BRX, box.TLY, box.BRX, box.BRY);
    C2DLineF bottom(box.BRX, box.BRY, box.TLX, box.BRY);
    C2DLineF left(box.TLX, box.BRY, box.TLX, box.TLY);
    if ((!top.OnLeft(Point1) && !right.OnLeft(Point1) && !bottom.OnLeft(Point1) && !left.OnLeft(Point1)) ||
        (!top.OnLeft(Point2) && !right.OnLeft(Point2) && !bottom.OnLeft(Point2) && !left.OnLeft(Point2)))
        return true;
    return false;
}
