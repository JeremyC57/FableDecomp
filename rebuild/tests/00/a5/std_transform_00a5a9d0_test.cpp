// 00a5a9d0 test: std::transform of C3DVector points into a back_inserter of vector<C2DVector> through the plane-coords functor
// ((p - origin).axis_x, (p - origin).axis_y); empty range leaves the vector alone and returns the inserter.
#include <stdio.h>
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_BACK_INSERTER
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
namespace {
class CTransformWorldCoordsToPlaneCoords {
public:
    CTransformWorldCoordsToPlaneCoords(const C3DVector& plane_origin, const C3DVector& axis_x, const C3DVector& axis_y)
        : PlaneOrigin(&plane_origin), AxisX(&axis_x), AxisY(&axis_y) { }
    C2DVector operator()(const C3DVector& pos) const
    {
        C3DVector offset = pos - *PlaneOrigin;
        return C2DVector(offset.Dot(*AxisX), offset.Dot(*AxisY));
    }
private:
    const C3DVector* PlaneOrigin;
    const C3DVector* AxisX;
    const C3DVector* AxisY;
};
}
namespace std {
template <class _InputIter, class _OutputIter, class _UnaryOperation>
_OutputIter transform(_InputIter __first, _InputIter __last, _OutputIter __result, _UnaryOperation __opr)
{
    for ( ; __first != __last; ++__first, ++__result)
        *__result = __opr(*__first);
    return __result;
}
}
int main()
{
    int ok = 1;
    C3DVector pts[5];
    for (int i = 0; i < 5; ++i) { pts[i].X = 1.0f + i; pts[i].Y = 2.0f * i; pts[i].Z = 3.0f - i; }
    C3DVector origin; origin.X = 1.0f; origin.Y = 1.0f; origin.Z = 1.0f;
    C3DVector ax; ax.X = 1.0f; ax.Y = 0.0f; ax.Z = 0.0f;
    C3DVector ay; ay.X = 0.0f; ay.Y = 2.0f; ay.Z = 1.0f;
    std::vector<C2DVector> out;
    std::back_insert_iterator<std::vector<C2DVector> > r =
        std::transform((const C3DVector*)pts, (const C3DVector*)pts + 5, std::back_inserter(out), CTransformWorldCoordsToPlaneCoords(origin, ax, ay));
    if (out.size() != 5) ok = 0;
    for (int i = 0; i < 5 && ok; ++i) {
        float dx = pts[i].X - 1.0f, dy = pts[i].Y - 1.0f, dz = pts[i].Z - 1.0f;
        if (out[i].X != dx) ok = 0;
        if (out[i].Y != 2.0f * dy + dz) ok = 0;
    }
    r = std::transform((const C3DVector*)pts, (const C3DVector*)pts, r, CTransformWorldCoordsToPlaneCoords(origin, ax, ay));
    if (out.size() != 5) ok = 0;
    *r = C2DVector(7.0f, 8.0f);                       // the returned inserter still appends to `out`
    if (out.size() != 6 || out[5].X != 7.0f) ok = 0;
    printf(ok ? "00a5a9d0_TEST PASS\n" : "00a5a9d0_TEST FAIL\n");
    return ok ? 0 : 1;
}