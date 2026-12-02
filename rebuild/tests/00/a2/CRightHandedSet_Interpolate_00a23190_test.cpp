// The stock test counts matrix conversions across the two paths through the production member.
#include <stdio.h>
#include <math.h>
#include <string.h>
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_SET
#define FABLE_RETAIL_CRIGHTHANDEDSET_PASS22_INTERPOLATE
#define FABLE_RETAIL_CQUATERNION_RHS_EARLY_PASS25
#define FABLE_RETAIL_CQUATERNION_TORIGHTHANDEDSET_FLOAT
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_SET_RHSET_INLINE
#include "engine/CRightHandedSet.h"
#include "engine/CQuaternion.h"

static unsigned conversions;
float GFastCosTable[1025];
float GFastArcCosTable[1026];
unsigned long GFastOneOverSqrtTable[128];

void CQuaternion::SetFromRotationMatrix(const CMatrix3x4& mat)
{
    ++conversions;
    float tr = mat.E11 + mat.E22 + mat.E33;
    if (tr > 0.0) {
        float s = (float)sqrt(tr + 1.0);
        W = s * 0.5;
        s = 0.5 / s;
        X = (mat.E32 - mat.E23) * s;
        Y = (mat.E13 - mat.E31) * s;
        Z = (mat.E21 - mat.E12) * s;
    } else {
        float m[3][3] = {
            { mat.E11, mat.E21, mat.E31 },
            { mat.E12, mat.E22, mat.E32 },
            { mat.E13, mat.E23, mat.E33 } };
        float q[4];
        int nxt[3] = { 1, 2, 0 };
        int i = 0;
        if (m[1][1] > m[0][0]) i = 1;
        if (m[2][2] > m[i][i]) i = 2;
        int j = nxt[i];
        int k = nxt[j];
        double s = sqrt((m[i][i] - (m[j][j] + m[k][k])) + 1.0f);
        q[i] = s * 0.5;
        if (s != 0.0) s = 0.5 / s;
        q[j] = (m[i][j] + m[j][i]) * s;
        q[k] = (m[i][k] + m[k][i]) * s;
        X = q[0];
        Y = q[1];
        Z = q[2];
        W = (m[j][k] - m[k][j]) * s;
    }
}
struct Basis : CRightHandedSet {
    void set(const C3DVector& up,const C3DVector& forward) {Up=up;Forward=forward;}
};
static bool close_vector(const C3DVector& a, const C3DVector& b) {
    return fabs(a.X-b.X)<0.008 && fabs(a.Y-b.Y)<0.008 && fabs(a.Z-b.Z)<0.008;
}
struct ReferenceVector { double x,y,z; };
static ReferenceVector unit(double x,double y,double z) {
    double length=sqrt(x*x+y*y+z*z);
    ReferenceVector value={x/length,y/length,z/length};
    return value;
}
static bool matches(const C3DVector& actual,const ReferenceVector& expected) {
    return fabs(actual.X-expected.x)<0.008 && fabs(actual.Y-expected.y)<0.008 && fabs(actual.Z-expected.z)<0.008;
}
#ifdef FABLE_TEST_MAKE_PERPENDICULAR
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
#endif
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
#ifdef FABLE_TEST_MAKE_PERPENDICULAR
    unsigned cases=0;
    for(int x=-5;x<=5;++x) for(int y=-4;y<=4;++y) for(int z=-3;z<=3;++z) {
        if(x==0 && y==0 && z==0) continue;
        C3DVector original_up(.3f,1.2f,.7f);
        C3DVector original_forward((float)x,(float)y,(float)z);
        ReferenceVector expected_forward=unit(x,y,z);
        double projection=original_up.X*expected_forward.x+original_up.Y*expected_forward.y+original_up.Z*expected_forward.z;
        ReferenceVector expected_up=unit(original_up.X-projection*expected_forward.x,
            original_up.Y-projection*expected_forward.y,original_up.Z-projection*expected_forward.z);
        Basis result;
        result.set(original_up,original_forward);
        result.MakePerpendicular();
        if(!matches(result.GetUp(),expected_up) || !matches(result.GetForward(),expected_forward) ||
           !matchesFastReference(original_up,original_forward,result.GetUp(),result.GetForward())) return 3;
        ++cases;
    }
    printf("00a22e10_TEST PASS (%u cases)\n",cases);
    return 0;
#else
    const C3DVector up(0,0,1);
    unsigned cases=0;
    for(int i=-3;i<=3;++i) for(int j=-3;j<=3;++j) for(int k=0;k<=4;++k) {
        double a=i*.25,b=j*.25,t=k*.25,angle=a+(b-a)*t;
        Basis from,to;
        from.set(up,C3DVector((float)-sin(a),(float)cos(a),0));
        to.set(up,C3DVector((float)-sin(b),(float)cos(b),0));
        conversions=0;
        CRightHandedSet result=from.Interpolate(to,(float)t);
        if(conversions!=2 || !close_vector(result.GetUp(),up) ||
           !close_vector(result.GetForward(),C3DVector((float)-sin(angle),(float)cos(angle),0))) { printf("rotation mismatch from=%d to=%d step=%d conversions=%u\n",i,j,k,conversions); return 1; }
        ++cases;
    }
    for(int k=0;k<=8;++k) {
        float t=k*.125f;
        Basis from,to; from.set(C3DVector(1,1,0),C3DVector(1,0,1)); to.set(C3DVector(1,2,0),C3DVector(0,0,1));
        conversions=0;
        CRightHandedSet result=from.Interpolate(to,t);
        ReferenceVector f=unit(1.0-t,0.0,1.0);
        double dot=f.x+(1.0+t)*f.y;
        ReferenceVector expected=unit(1.0-dot*f.x,1.0+t-dot*f.y,-dot*f.z);
        if(conversions || !matches(result.GetForward(),f) || !matches(result.GetUp(),expected)) {
            printf("direct branch t=%g conversions=%u, forward=(%g,%g,%g), up=(%g,%g,%g)\n",
                t,conversions,result.GetForward().X,result.GetForward().Y,result.GetForward().Z,
                result.GetUp().X,result.GetUp().Y,result.GetUp().Z);
            return 2;
        }
        ++cases;
    }
    printf("00a23190_TEST PASS (%u cases)\n",cases); return 0;
#endif
}