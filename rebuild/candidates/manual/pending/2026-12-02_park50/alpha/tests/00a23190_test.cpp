// The linked interpolation function uses the landed matrix-to-quaternion arithmetic.
#include <stdio.h>
#include <math.h>
#include <string.h>
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_SET
#define FABLE_RETAIL_CRIGHTHANDEDSET_PASS22_INTERPOLATE
#define FABLE_RETAIL_RIGHTHANDEDSET_INTERPOLATE_PASS30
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
static C3DVector unit(const C3DVector& v) {
    float n=(float)sqrt(v.X*v.X+v.Y*v.Y+v.Z*v.Z);
    return C3DVector(v.X/n,v.Y/n,v.Z/n);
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
           !close_vector(result.GetForward(),C3DVector((float)-sin(angle),(float)cos(angle),0))) return 1;
        ++cases;
    }
    for(int k=0;k<=8;++k) {
        float t=k*.125f;
        Basis from,to; from.set(C3DVector(1,1,0),C3DVector(1,0,1)); to.set(C3DVector(1,2,0),C3DVector(0,0,1));
        conversions=0;
        CRightHandedSet result=from.Interpolate(to,t);
        C3DVector f=unit(C3DVector(1-t,0,1)),u(1,1+t,0);
        float dot=f.X*u.X+f.Y*u.Y+f.Z*u.Z;
        C3DVector expected=unit(C3DVector(u.X-dot*f.X,u.Y-dot*f.Y,u.Z-dot*f.Z));
        if(conversions || !close_vector(result.GetForward(),f) || !close_vector(result.GetUp(),expected)) return 2;
        ++cases;
    }
    printf("00a23190_TEST PASS (%u cases)\n",cases); return 0;
}
