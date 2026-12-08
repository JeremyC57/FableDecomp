// C2DLineF::Intersects2D(const C2DLineF& line) const -- do two 2D segments touch or cross? True when they share an end point
//   (C2DVector::operator==, within DELTA_NOTIONAL_ZERO), else when each segment's end points lie on opposite sides of the other.
// Leaf: ?Intersects2D@C2DLineF@@QBE_NABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A57030, 265 bytes, thiscall, `ret 4`. Identity: FableWin.pdb 0x0324CC70 (lib_line.obj).
// Shape: FableWin 0x0324CC70 statement for statement: the four operator== tests, the locals for OnLeft(line.Point1/Point2), and the
//   nested ifs with the line.OnLeft(Point1/Point2) block written in both arms (VC7.1 tail-merges the two copies at 0x00A57100 and
//   calls the Point2 test first in each pair). Locals: FableWin.pdb S_BPREL32 on_left_1_start / _end (-4 / -3: line.OnLeft(Point1 /
//   Point2)) and on_left_2_start / _end (-2 / -1: OnLeft(line.Point1 / Point2)), one function-scope set.
// Debt (R3, EXTRA_RULES 2026-11-27 step 3): C2DLineF::OnLeft (retail 0x00A56FF0, landed row, its text verbatim, EQ) is defined
//   strongly here: retail compiles it first in the same object, and Intersects2D keeps ecx / edx live across its four calls only
//   because VC7.1 knows the callee's register use; resolved by object mode with 0x00A56FF0.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DLINEF_INTERSECTS2D
#include "engine/C2DLineF.h"

bool C2DLineF::OnLeft(const C2DVector& pos) const
{
    C2DVector dir(Point2.X - Point1.X, Point2.Y - Point1.Y);
    C2DVector normal(-dir.Y, dir.X);
    C2DVector rel(pos.X - Point1.X, pos.Y - Point1.Y);
    return rel.Dot(normal) > 0.0f ? true : false;
}

bool C2DLineF::Intersects2D(const C2DLineF& line) const
{
    bool on_left_1_start, on_left_1_end, on_left_2_start, on_left_2_end;
    if (Point1 == line.Point1 || Point1 == line.Point2 || Point2 == line.Point1 || Point2 == line.Point2)
        return true;
    on_left_2_start = OnLeft(line.Point1);
    on_left_2_end = OnLeft(line.Point2);
    if (on_left_2_start) {
        if (on_left_2_end)
            return false;
        on_left_1_start = line.OnLeft(Point1);
        on_left_1_end = line.OnLeft(Point2);
        if (on_left_1_start) {
            if (on_left_1_end)
                return false;
        } else if (!on_left_1_end)
            return false;
    } else {
        if (!on_left_2_end)
            return false;
        on_left_1_start = line.OnLeft(Point1);
        on_left_1_end = line.OnLeft(Point2);
        if (on_left_1_start) {
            if (on_left_1_end)
                return false;
        } else if (!on_left_1_end)
            return false;
    }
    return true;
}