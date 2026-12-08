// 00a57030 test: C2DLineF::Intersects2D -- shared end points (within DELTA_NOTIONAL_ZERO) intersect; crossing segments intersect;
// parallel, disjoint and T-short segments do not.
#include <stdio.h>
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
const float DELTA_NOTIONAL_ZERO = 1e-4f;
static C2DLineF L(float a, float b, float c, float d) { C2DLineF l; l.Point1.X = a; l.Point1.Y = b; l.Point2.X = c; l.Point2.Y = d; return l; }
int main()
{
    int ok = 1;
    ok = ok && L(0, 0, 2, 2).Intersects2D(L(0, 2, 2, 0));          // X crossing
    ok = ok && L(0, 2, 2, 0).Intersects2D(L(0, 0, 2, 2));
    ok = ok && !L(0, 0, 2, 0).Intersects2D(L(0, 1, 2, 1));         // parallel
    ok = ok && !L(0, 0, 1, 1).Intersects2D(L(3, 0, 2, 1));         // apart
    ok = ok && !L(0, 0, 4, 0).Intersects2D(L(2, 1, 2, 3));         // straddle fails one way
    ok = ok && !L(2, 1, 2, 3).Intersects2D(L(0, 0, 4, 0));
    ok = ok && L(0, 0, 1, 0).Intersects2D(L(1.00005f, 0, 5, 5));   // shared end (Point2 == line.Point1) within epsilon
    ok = ok && L(0, 0, 1, 0).Intersects2D(L(5, 5, 0, 0.00005f));   // Point1 == line.Point2
    ok = ok && !L(0, 0, 1, 0).Intersects2D(L(1.001f, 0, 5, 5));    // just outside epsilon, no crossing
    ok = ok && L(-1, -1, 1, 1).Intersects2D(L(1, -1, -1, 1));
    ok = ok && L(0, 0, 0, 4).Intersects2D(L(-1, 2, 1, 2));
    ok = ok && L(0, 0, 0, 4).Intersects2D(L(1, 2, -1, 2));
    printf(ok ? "00a57030_TEST PASS\n" : "00a57030_TEST FAIL\n");
    return ok ? 0 : 1;
}