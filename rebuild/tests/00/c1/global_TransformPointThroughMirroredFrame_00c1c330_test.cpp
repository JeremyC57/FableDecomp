#include <cassert>
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_C3DVECTOR_LIBPK_CODA_COPY_BODY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_CODA_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_OUTOFLINE
#include "libpk/SoundPosition.h"

static C3DVector Vector(float x, float y, float z)
{
    C3DVector result;
    result.X=x; result.Y=y; result.Z=z;
    return result;
}
static C3DVector Apply(const float* matrix, const C3DVector& p)
{
    return Vector(p.X*matrix[0]+p.Y*matrix[3]+p.Z*matrix[6]+matrix[9],
                  p.X*matrix[1]+p.Y*matrix[4]+p.Z*matrix[7]+matrix[10],
                  p.X*matrix[2]+p.Y*matrix[5]+p.Z*matrix[8]+matrix[11]);
}
void FABLE_FASTCALL CallTransformHelperPoint(C3DVector*, const CMatrix3x4&, const C3DVector&, const CMatrix3x4&, bool);

int main()
{
    unsigned cases = 0;
    for (int seed=-5; seed<=5; ++seed) {
        float first[12], second[12];
        for (int i=0; i<12; ++i) {
            first[i] = float((i+seed+16)%7-3)*0.25f;
            second[i] = float((3*i+seed+16)%7-3)*0.5f;
        }
        CMatrix3x4 a,b;
        std::memcpy(&a,first,sizeof(first));
        std::memcpy(&b,second,sizeof(second));
        for (int x=-3; x<=3; ++x) for (int y=-3; y<=3; ++y) for (int z=-3; z<=3; ++z) {
            C3DVector point=Vector(float(x),float(y),float(z)), got;
            for (int mirrored=0; mirrored<2; ++mirrored) {
                C3DVector expected=Apply(first,point);
                if (mirrored) {
                    if (expected.Z<0) expected.Z=-expected.Z;
                    expected=Apply(second,expected);
                }
                CallTransformHelperPoint(&got,a,point,b,mirrored!=0);
                assert(got.X==expected.X && got.Y==expected.Y && got.Z==expected.Z);
                ++cases;
            }
        }
    }
    assert(cases==7546);
    std::puts("00c1c330_TEST PASS 7546");
    return 0;
}
