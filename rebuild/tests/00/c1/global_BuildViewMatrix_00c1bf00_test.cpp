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
static CMatrix3x4* expectedTarget;
static float expected[12];
static int crosses, dots, inversions;
const C3DVector C3DVector::Cross(const C3DVector& v) const {
    ++crosses;
    return Vector(Y*v.Z-Z*v.Y,Z*v.X-X*v.Z,X*v.Y-Y*v.X);
}
float C3DVector::DotProduct(const C3DVector& v) const { ++dots; return X*v.X+Y*v.Y+Z*v.Z; }
void FABLE_FASTCALL InvertMatrix3x4(CMatrix3x4* out,const CMatrix3x4& frame) {
    ++inversions;
    assert(out==expectedTarget);
    float actual[12]; std::memcpy(actual,&frame,sizeof(actual));
    for (int i=0;i<12;++i) assert(actual[i]==expected[i]);
}
void FABLE_FASTCALL BuildViewMatrixCaller(CMatrix3x4*,const C3DVector*,C3DVector,C3DVector);
int main() {
    CMatrix3x4 inverse;
    expectedTarget=&inverse;
    for (int i=-4;i<=4;++i) for(int j=-3;j<=3;++j) for(int k=-4;k<=4;++k) {
        C3DVector position=Vector(float(i),float(j),float(k));
        C3DVector front=Vector(float(j),1.0f,float(k));
        C3DVector top=Vector(float(k),float(i),-1.0f);
        float right[3]={top.Y*front.Z-top.Z*front.Y,top.Z*front.X-top.X*front.Z,top.X*front.Y-top.Y*front.X};
        float axes[9]={right[0],top.X,front.X,right[1],top.Y,front.Y,right[2],top.Z,front.Z};
        std::memcpy(expected,axes,sizeof(axes));
        for(int axis=0;axis<3;++axis) expected[9+axis]=-(position.X*axes[axis]+position.Y*axes[axis+3]+position.Z*axes[axis+6]);
        BuildViewMatrixCaller(&inverse,&position,top,front);
    }
    assert(crosses==567 && dots==1701 && inversions==567);
    std::puts("00c1bf00_TEST PASS 567");return 0;
}
