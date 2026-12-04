#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPLANE
#define FABLE_RETAIL_CPLANE_NORMAL_DISTANCE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPLANE_DECL
#include "engine/C3DVector.h"
#include "engine/CPlane.h"
#include "engine/CMatrix3x4.h"
#include <math.h>
#include <stdio.h>

#ifndef NEXT50_MATRIX_EXTERNAL_PROVIDERS
#include "../src/compiled/00/a1/C3DVector_AccurateNormalise_00a14440.cpp"
#include "../src/compiled/00/a4/CPlane_Initialise_00a42140.cpp"
#endif
static bool nearValue(float got, double expected)
{
    return fabs(got - expected) < 0.00005;
}
int main()
{
    unsigned int cases = 0;
    for (int x=-4; x<=4; ++x) for (int y=-4; y<=4; ++y)
        for (int step=-3; step<=3; ++step) {
            CMatrix3x4 matrix;
            matrix.E11=0; matrix.E12=2; matrix.E13=0;
            matrix.E21=-3; matrix.E22=0; matrix.E23=0;
            matrix.E31=0; matrix.E32=0; matrix.E33=1;
            matrix.E41=step; matrix.E42=-2; matrix.E43=1;
            CPlane plane;
            plane.Normal.X=float(x); plane.Normal.Y=float(y); plane.Normal.Z=1;
            plane.Distance=float(step)/2;
            double nx=-3*y, ny=2*x, nz=1;
            double length=sqrt(nx*nx+ny*ny+nz*nz);
            double distance=(nx*(nx*plane.Distance+step)+ny*(ny*plane.Distance-2)+nz*(nz*plane.Distance+1))/length;
            matrix.TransformPlane(plane);
            if (!nearValue(plane.Normal.X,nx/length) || !nearValue(plane.Normal.Y,ny/length)
                    || !nearValue(plane.Normal.Z,nz/length) || !nearValue(plane.Distance,distance)) return 1;
            ++cases;
        }
    printf("00a112f0_TEST PASS %u affine transforms\n",cases);
    return 0;
}