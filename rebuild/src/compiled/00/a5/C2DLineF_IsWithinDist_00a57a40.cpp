// Leaf: ?IsWithinDist@C2DLineF@@QAE_NABVC2DVector@@M@Z
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_NAV_WIDTH_PASS30
#include "engine/C2DLineF.h"

bool C2DLineF::IsWithinDist(const C2DVector& point, float distance)
{
    const C2DVector midpoint = (Point2 + Point1) * 0.5f;
    const C2DVector direction = Point1 - Point2;
    const C2DVector offset = point - midpoint;
    const float lengthSquared = direction.GetSquaredMagnitude();
    return lengthSquared * 0.25f + distance * distance > offset.GetSquaredMagnitude();
}
