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

#include <assert.h>
#include <stdio.h>
static C2DLineF Line(float x1,float y1,float x2,float y2){return C2DLineF(x1,y1,x2,y2);}
int main(){C2DBoxF b;b.TLX=0;b.TLY=10;b.BRX=10;b.BRY=0;
assert(Line(1,1,2,2).ContainedBy(b));assert(Line(-1,5,5,5).ContainedBy(b));assert(Line(5,5,11,5).ContainedBy(b));
assert(!Line(-2,5,-1,5).ContainedBy(b));assert(!Line(-2,5,12,5).ContainedBy(b));assert(Line(0,0,-2,-2).ContainedBy(b));
assert(Line(10,10,12,12).ContainedBy(b));assert(!Line(1,11,9,12).ContainedBy(b));
C2DLineF e(0,0,1,0);assert(e.OnLeft(C2DVector(0.5f,1.0f)));assert(!e.OnLeft(C2DVector(0.5f,-1.0f)));assert(!e.OnLeft(C2DVector(2.0f,0.0f)));
puts("00a577b0_TEST PASS");return 0;}
