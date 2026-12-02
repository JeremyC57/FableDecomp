// Grouped interpolation fixture linked to the original-length matrix conversion and basis normalisation objects.
#include <stdio.h>
#include <math.h>
#include <string.h>
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_INTERPOLATE_DECLARATION
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_SET
#define FABLE_RETAIL_CRIGHTHANDEDSET_PASS22_INTERPOLATE
#include "engine/CRightHandedSet.h"

class CEnginePrimitivePrepareInfo;
const CEnginePrimitivePrepareInfo* g_pCurrentPrimitivePrepareInfo = 0;
float GFastCosTable[1025];
float GFastArcCosTable[1026];
unsigned long GFastOneOverSqrtTable[128];

struct Basis : CRightHandedSet {
    void set(const C3DVector& up,const C3DVector& forward) {Up=up;Forward=forward;}
};
static bool close_vector(const C3DVector& a, const C3DVector& b) {
    return fabs(a.X-b.X)<0.008 && fabs(a.Y-b.Y)<0.008 && fabs(a.Z-b.Z)<0.008;
}
static C3DVector unit(const C3DVector& v) {
    float n=(float)sqrt(v.X*v.X+v.Y*v.Y+v.Z*v.Z);
    return C3DVector(v.X/n,v.Y/n,v.Z/n);
}

static C3DVector rotated(const C3DVector& v, const C3DVector& axis, double angle) {
    double c=cos(angle), s=sin(angle);
    double projection=(v.X*axis.X+v.Y*axis.Y+v.Z*axis.Z)*(1.0-c);
    return C3DVector((float)(v.X*c+(axis.Y*v.Z-axis.Z*v.Y)*s+axis.X*projection),
                     (float)(v.Y*c+(axis.Z*v.X-axis.X*v.Z)*s+axis.Y*projection),
                     (float)(v.Z*c+(axis.X*v.Y-axis.Y*v.X)*s+axis.Z*projection));
}
struct ReferenceVector { double x,y,z; };
static ReferenceVector referenceUnit(double x,double y,double z) {
    double length=sqrt(x*x+y*y+z*z);
    ReferenceVector value={x/length,y/length,z/length};
    return value;
}
static bool matches(const C3DVector& actual,const ReferenceVector& expected) {
    return fabs(actual.X-expected.x)<0.008 && fabs(actual.Y-expected.y)<0.008 && fabs(actual.Z-expected.z)<0.008;
}
// Model the original table seed and its single Newton step independently of the production member.
static float inverseRootReference(float value) {
    unsigned bits;
    memcpy(&bits,&value,sizeof(bits));
    unsigned seed=(((0x17c-((bits>>23)&255))>>1)<<23) |
                  ((unsigned)GFastOneOverSqrtTable[(bits>>17)&127]<<15);
    float estimate;
    memcpy(&estimate,&seed,sizeof(estimate));
    return (3.0f-estimate*estimate*value)*estimate*0.5f;
}
static bool matchesFastReference(const C3DVector& up,const C3DVector& forward,
                                 const C3DVector& actualUp,const C3DVector& actualForward) {
    float inv=inverseRootReference(forward.X*forward.X+forward.Y*forward.Y+forward.Z*forward.Z);
    float fx=forward.X*inv, fy=forward.Y*inv, fz=forward.Z*inv;
    float projection=up.Y*fy;
    projection+=up.Z*fz;
    projection+=up.X*fx;
    float ux=up.X-fx*projection, uy=up.Y-fy*projection, uz=up.Z-fz*projection;
    inv=inverseRootReference(ux*ux+uy*uy+uz*uz);
    return fabs(actualForward.X-fx)<.00001 && fabs(actualForward.Y-fy)<.00001 &&
           fabs(actualForward.Z-fz)<.00001 && fabs(actualUp.X-ux*inv)<.00001 &&
           fabs(actualUp.Y-uy*inv)<.00001 && fabs(actualUp.Z-uz*inv)<.00001;
}

int main() {
    const double pi=acos(-1.0);
    for (unsigned i=0;i<1026;++i) GFastArcCosTable[i]=(float)acos((double)i/512.5-1.0);
    for (unsigned j=0;j<1025;++j) GFastCosTable[j]=(float)cos(2*pi*j/1024);
    for (unsigned k=0;k<128;++k) {
        unsigned u=(k|0x1f80U)<<17; float value;
        memcpy(&value,&u,sizeof value); value=(float)(1.0/sqrt(value));
        memcpy(&u,&value,sizeof u); GFastOneOverSqrtTable[k]=((u+0x2000U)>>15)&255;
    }
    GFastOneOverSqrtTable[64]=255;

    C3DVector axes[5]={C3DVector(0,0,1),C3DVector(0,1,0),C3DVector(1,0,0),
                       unit(C3DVector(1,2,3)),unit(C3DVector(-2,3,-1))};
    const C3DVector up(0,0,1),forward(0,1,0);
    unsigned cases=0;
    for(int axis=0;axis<5;++axis) for(int a=-12;a<=12;a+=2) for(int b=-12;b<=12;b+=2) {
        double start=.245*a, end=.245*b, arc=end-start;
        if(arc>pi)arc-=2*pi;
        if(arc < -pi)arc+=2*pi;
        Basis from,to;
        from.set(rotated(up,axes[axis],start),rotated(forward,axes[axis],start));
        to.set(rotated(up,axes[axis],end),rotated(forward,axes[axis],end));
        for(int step=0;step<=8;++step) {
            float t=step*.125f;
            CRightHandedSet result=from.Interpolate(to,t);
            if(!close_vector(result.GetUp(),rotated(up,axes[axis],start+arc*t)) ||
               !close_vector(result.GetForward(),rotated(forward,axes[axis],start+arc*t))) {
                printf("rotation mismatch axis=%d from=%d to=%d step=%d\n",axis,a,b,step);
                return 1;
            }
            ++cases;
        }
    }
    for(int k=0;k<=8;++k) {
        float t=k*.125f;
        Basis from,to; from.set(C3DVector(1,1,0),C3DVector(1,0,1)); to.set(C3DVector(1,2,0),C3DVector(0,0,1));
        CRightHandedSet result=from.Interpolate(to,t);
        C3DVector f=unit(C3DVector(1-t,0,1)),u(1,1+t,0);
        float dot=f.X*u.X+f.Y*u.Y+f.Z*u.Z;
        C3DVector expected=unit(C3DVector(u.X-dot*f.X,u.Y-dot*f.Y,u.Z-dot*f.Z));
        if(!close_vector(result.GetForward(),f) || !close_vector(result.GetUp(),expected)) return 2;
        ++cases;
    }
    for (int x = -5; x <= 5; ++x) {
        for (int y = -4; y <= 4; ++y) {
            C3DVector a((float)x, (float)y, (float)(x-y));
            C3DVector b((float)(y+2), (float)(x-3), (float)(x+y));
            for (int k = -3; k <= 10; ++k) {
                float t = k * .125f;
                C3DVector result = a.Interpolate(b,t);
                C3DVector alias = a.Interpolate(a,t);
                if (result.X != a.X+(b.X-a.X)*t ||
                    result.Y != a.Y+(b.Y-a.Y)*t ||
                    result.Z != a.Z+(b.Z-a.Z)*t ||
                    alias.X != a.X || alias.Y != a.Y || alias.Z != a.Z)
                    return 4;
                ++cases;
            }
        }
    }
    for(int x=-5;x<=5;++x) for(int y=-4;y<=4;++y) for(int z=-3;z<=3;++z) {
        if(x==0 && y==0 && z==0) continue;
        C3DVector original_up(.3f,1.2f,.7f);
        C3DVector original_forward((float)x,(float)y,(float)z);
        ReferenceVector expected_forward=referenceUnit(x,y,z);
        double projection=original_up.X*expected_forward.x+original_up.Y*expected_forward.y+original_up.Z*expected_forward.z;
        ReferenceVector expected_up=referenceUnit(original_up.X-projection*expected_forward.x,
            original_up.Y-projection*expected_forward.y,original_up.Z-projection*expected_forward.z);
        Basis result;
        result.set(original_up,original_forward);
        result.MakePerpendicular();
        if(!matches(result.GetUp(),expected_up) || !matches(result.GetForward(),expected_forward) ||
           !matchesFastReference(original_up,original_forward,result.GetUp(),result.GetForward())) return 3;
        ++cases;
    }
    printf("00a23190_JOINT PASS (%u cases)\n",cases); return 0;
}
