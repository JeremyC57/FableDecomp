#define FABLE_RETAIL_CCAMERA_SETVIEW
#define FABLE_RETAIL_CCAMERA_UP_DIRECTION
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_NORMALISE
#define FABLE_RETAIL_CRIGHTHANDEDSET_SET
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CCamera.h"
#include <math.h>
#include <stdio.h>

#ifndef NEXT50_LINK_NORMALISE_SEPARATELY
#include "../src/compiled/00/a1/C3DVector_AccurateNormalise_00a14440.cpp"
#endif

static bool closeTo(const C3DVector& actual, const C3DVector& from)
{
    double x = from.X, y = from.Y, z = from.Z;
    double length = sqrt(x*x + y*y + z*z);
    return fabs(actual.X-x/length)<0.000002 && fabs(actual.Y-y/length)<0.000002 &&
           fabs(actual.Z-z/length)<0.000002;
}

int main()
{
    CCamera camera;
    unsigned cases=0;
    for (int i=-8; i<=8; ++i)
        for (int j=-8; j<=8; ++j) {
            C3DVector view, up;
            view.X=float(i); view.Y=float(j); view.Z=2.5f;
            up.X=float(j+1); up.Y=-4.0f; up.Z=float(i-j);
            camera.SetView(view,up);
            if (!closeTo(camera.PeekUpDirection(),up) || !closeTo(camera.PeekViewDirection(),view)) return 1;
            camera.SetView(camera.PeekUpDirection(),camera.PeekViewDirection());
            if (!closeTo(camera.PeekUpDirection(),view) || !closeTo(camera.PeekViewDirection(),view)) return 2;
            ++cases;
        }
    printf("00a0be30_TEST PASS %u camera cases\n",cases);
    return 0;
}