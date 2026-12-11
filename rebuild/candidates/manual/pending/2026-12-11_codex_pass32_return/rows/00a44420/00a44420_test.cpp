#include <stdio.h>
#include <string.h>
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DVector.h"
bool __fastcall GFIsPointInTriangle(const C3DVector& a, const C3DVector& b, const C3DVector& c,
                                    const C3DVector& normal, const C3DVector& point);
#else
#include "00a44420.cpp"
#endif
extern const float DELTA_NOTIONAL_ZERO = 0.0001f;

static int cases, errors;
static void check(const C3DVector& a, const C3DVector& b, const C3DVector& c,
                  const C3DVector& normal, const C3DVector& point, bool expected)
{
    ++cases;
    if (GFIsPointInTriangle(a,b,c,normal,point) != expected)
        ++errors;
}
static C3DVector permute(int axis, float x, float y, float z)
{
    if (axis == 1) return C3DVector(z,x,y);
    if (axis == 2) return C3DVector(y,z,x);
    return C3DVector(x,y,z);
}
int main()
{
    for (int axis = 0; axis != 3; ++axis) {
        for (int sign = -1; sign <= 1; sign += 2) {
            const C3DVector a = permute(axis, 1, 2, -3);
            const C3DVector b = permute(axis, 5, 2, -3);
            const C3DVector c = permute(axis, 1, 2 + 4*sign, -3);
            const C3DVector normal = permute(axis, 0, 0, float(-sign));
            for (int i = -2; i <= 10; ++i) {
                for (int j = -2; j <= 10; ++j) {
                    for (int depth = -1; depth <= 1; ++depth) {
                        const C3DVector p = permute(axis, 1+i*0.5f, 2+j*sign*0.5f, float(-3+depth));
                        check(a,b,c,normal,p,i >= 0 && j >= 0 && i+j <= 8);
                    }
                }
            }
        }
    }
    const C3DVector a(0,0,0), b(1,0,0), c(0,1,0), normal(0,0,-1);
    check(a,b,c,normal,C3DVector(0.25f,-DELTA_NOTIONAL_ZERO,0), true);
    check(a,b,c,normal,C3DVector(0.25f,-DELTA_NOTIONAL_ZERO*1.001f,0), false);
    check(a,b,c,normal,C3DVector(-DELTA_NOTIONAL_ZERO,0.25f,0), true);
    check(a,b,c,normal,C3DVector(-DELTA_NOTIONAL_ZERO*1.001f,0.25f,0), false);
    check(a,b,c,a,C3DVector(-5,-9,5), true);
    check(a,a,a,normal,C3DVector(-5,-9,5), true);
    unsigned long bits = 0x7fc00000;
    float nan;
    memcpy(&nan,&bits,sizeof(nan));
    check(a,b,c,normal,C3DVector(nan,0,0), false);
    check(a,b,c,C3DVector(0,0,nan),a, false);
    printf("cases=%d errors=%d\n", cases, errors);
    puts(errors ? "00a44420_TEST FAIL" : "00a44420_TEST PASS");
    return errors != 0;
}
