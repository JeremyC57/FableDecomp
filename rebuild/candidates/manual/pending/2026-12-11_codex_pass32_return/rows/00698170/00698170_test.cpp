// Native volume-query fixture. Link with the release object by defining FABLE_TEST_LINK_SUBJECT.
#include <stdio.h>
#include <string.h>
#include <math.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00698170.cpp"
#else
#define FABLE_RETAIL_C3DVECTOR_CROSS_OPERATOR_PASS29
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR_CROSS_GROUP_LEADING_PRODUCTS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCAMERA_FOV
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_ISPOSINVIEWINGFRUSTRUM
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_GETPOSITION_INLINE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CONST_ACCESSORS
#define FABLE_RETAIL_NCAMERAMODES_CBASE_GETOBSERVEDPOS_INLINE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCamera.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CBase.h"
#include <math.h>
extern const float DELTA_NOTIONAL_ZERO;


#endif

extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
static unsigned long managerStorage[(sizeof(CGameCameraManager)+3)/4];
static unsigned long modeStorage[(sizeof(NCameraModes::CBase)+3)/4];
static CGameCameraManager* manager = reinterpret_cast<CGameCameraManager*>(managerStorage);
static NCameraModes::CBase* mode = reinterpret_cast<NCameraModes::CBase*>(modeStorage);
static C3DVector eye(3,4,5), target, origin(2,-1,7), expected[4];
static int order[4], mask, wanted, samples, fovReads, normalizations, errors;
static float angle;
bool __fastcall GFAssertFailed(const char*,const char*,const char*,unsigned long) { ++errors; return false; }
static void check(bool ok) { if (!ok) ++errors; }
static bool near(float x,float y) { return fabs(x-y)<0.00002; }
static bool equal(const C3DVector& x,const C3DVector& y) {return near(x.X,y.X)&&near(x.Y,y.Y)&&near(x.Z,y.Z);}
template<class T> static T& field(void* storage,unsigned long offset) {
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(storage)+offset);
}
float CCamera::GetFOV() const {
    check(this==&field<CCamera>(manager,4)); ++fovReads; return angle;
}
C3DVector& C3DVector::AccurateNormalise() {
    const float len=(float)sqrt(X*X+Y*Y+Z*Z);
    check(len>0.0f); X/=len; Y/=len; Z/=len; ++normalizations; return *this;
}
bool NCameraModes::CTools::IsPosInViewingFrustrum(const C3DVector& point,const C3DVector& lookAt,
                                                  const C3DVector& camera,float fov) const {
    check(this==&field<NCameraModes::CTools>(manager,0x78));
    check(equal(lookAt,target)&&equal(camera,eye)&&fov==angle);
    check(samples<wanted);
    if(samples>=wanted) return false;
    const int which=order[samples++];
    check(equal(point,expected[which])); return (mask&(1<<which))!=0;
}
static C3DVector unit(float x,float y,float z) {
    const float length=(float)sqrt(x*x+y*y+z*z);
    return C3DVector(x/length,y/length,z/length);
}
static void run(float dx,float dy,float dz,float radius,int flags) {
    target=C3DVector(eye.X+dx,eye.Y+dy,eye.Z+dz);
    field<C3DVector>(mode,0x54)=eye;
    field<C3DVector>(mode,0x10)=target;
    field<NCameraModes::CBase*>(manager,0x98)=mode;
    angle=0.625f;
    mask=flags; wanted=samples=fovReads=normalizations=0;
    const bool valid=fabs(dy)>DELTA_NOTIONAL_ZERO || fabs(dz)>DELTA_NOTIONAL_ZERO;
    if(valid) {
        const C3DVector a=fabs(dy)>DELTA_NOTIONAL_ZERO ? unit(1,-(dx+dz)/dy,1) : unit(1,1,-(dx+dy)/dz);
        const C3DVector c=unit(a.Y*dz-a.Z*dy,a.Z*dx-a.X*dz,a.X*dy-a.Y*dx);
        C3DVector axes[2]={a,c};
        for(int i=0;i<4;++i) {
            float d=(i%2==0)?radius:-radius;
            const C3DVector& v=axes[i/2];
            expected[i]=C3DVector(origin.X+d*v.X,origin.Y+d*v.Y,origin.Z+d*v.Z);
        }
        order[wanted++]=0;
        if(mask&1) order[wanted++]=1;
        order[wanted++]=2;
        if(mask&4) order[wanted++]=3;
    }
    bool result=manager->CGameCameraManager::IsVolumeInViewingFrustrum(origin,radius);
    check(result==(valid&&mask==15)); check(samples==wanted&&fovReads==1&&normalizations==(valid?2:0));
}
int main() {
    for(int mask=0;mask<16;++mask) {
        run(0,2,0,2,mask); run(-1,-2,3,1,mask); run(0,0,3,4,mask);
        run(0,0,-2,0,mask); run(7,0,0,2,mask); run(0,0,0,2,mask);
    }
    if(errors) {printf("00698170_TEST FAIL %d\n",errors);return 1;}
    puts("00698170_TEST PASS");return 0;
}
