#define FABLE_RETAIL_CAMERA_FIRST_PERSON_PASS33
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER_INPUT
#define FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_LOOKAROUND
#define FABLE_RETAIL_CGAMECAMERAMANAGER_GETOBSERVEDTHING
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_ROLLING_AVERAGE
#include "engine/CThingGameObject.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CFirstPerson.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"
#include "fable_assert.h"

#include <math.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>

bool __fastcall GFAssertFailed(const char*,const char*,const char*,unsigned long) { assert(false); return false; }

static unsigned long modeWords[0xd4/4], managerWords[96], toolsWord;
static unsigned callsToObserved, callsToTools, callsToNormalise, callsToRotate;
static C3DVector pitchAxis, beforePitch;
static float observedPitch;

static bool near(float a,float b) { return fabs(a-b)<0.00004f; }
static void checkVec(const C3DVector& v,float x,float y,float z) { assert(near(v.X,x)&&near(v.Y,y)&&near(v.Z,z)); }
static float& field(unsigned offset) { return *reinterpret_cast<float*>(modeWords+offset/4); }
static C3DVector& vec(unsigned offset) { return *reinterpret_cast<C3DVector*>(modeWords+offset/4); }
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    assert(this==reinterpret_cast<CBaseIntelligentPointer*>(managerWords+0x100/4));
    ++callsToObserved;
    return reinterpret_cast<CBaseObject*>(managerWords);
}
inline const NCameraModes::CTools& NCameraModes::CBase::GetCamTools() const {
    assert(this==reinterpret_cast<const NCameraModes::CBase*>(modeWords));
    ++callsToTools;
    return *reinterpret_cast<NCameraModes::CTools*>(&toolsWord);
}
inline C3DVector& C3DVector::AccurateNormalise() {
    ++callsToNormalise;
    double length=sqrt((double)X*X + (double)Y*Y + (double)Z*Z);
    if(length>0.0) { X=float(X/length); Y=float(Y/length); Z=float(Z/length); }
    return *this;
}
inline void C3DVector::Rotate(const C3DVector& axis,float angle) {
    ++callsToRotate; pitchAxis=axis; beforePitch=*this; observedPitch=angle;
    // The external rotation uses a nonunit result in this fixture to expose the
    // second normalisation and the direction added to the final camera position.
    X=2; Y=3; Z=6;
}
struct CameraFixture : NCameraModes::CBase { using NCameraModes::CBase::GetCamTools; };
int main() {
    C3DVector direction(0,3,4);
    direction.AccurateNormalise();
    checkVec(direction,0,0.6f,0.8f);
    direction.Rotate(C3DVector(1,0,0),0.25f);
    checkVec(direction,2,3,6);
    assert(reinterpret_cast<CBaseIntelligentPointer*>(managerWords+0x100/4)->GetPItem()==reinterpret_cast<CBaseObject*>(managerWords));
    assert(&reinterpret_cast<CameraFixture*>(modeWords)->GetCamTools()==reinterpret_cast<NCameraModes::CTools*>(&toolsWord));
    const float pitch[] = {-1,-85.0f/360.0f,-0.1f,0,50.0f/360.0f,0.5f};
    const float yaw[] = {-0.25f,0,0.125f,0.25f};
    for(unsigned i=0;i<6;++i) for(unsigned j=0;j<4;++j) for(unsigned k=0;k<8;++k) {
        memset(modeWords,0,sizeof(modeWords));
        modeWords[0x40/4]=reinterpret_cast<unsigned long>(managerWords);
        field(0xa4)=2.5f; field(0xa8)=k&1?-1.75f:2.25f;
        vec(0xac)=C3DVector(1,-2,4);
        vec(0xb8)=k&2?C3DVector(3,4,2):C3DVector(1,0,0);
        field(0xc4)=pitch[i]; field(0xc8)=yaw[j]; field(0xcc)=0.25f; field(0xd0)=-0.5f;
        field(0x98)=(k&4)?-0.75f:0.5f; field(0x9c)=(k&4)?1.0f:-0.25f;
        float rsX=(field(0xcc)*0.5f+field(0x98))*(2.0f/3.0f);
        float rsY=(field(0xd0)*0.5f+field(0x9c))*(2.0f/3.0f);
        float theta=pitch[i]+0.01f*rsY;
        if(theta<-85.0f/360.0f)theta=-85.0f/360.0f;
        if(theta>50.0f/360.0f)theta=50.0f/360.0f;
        float phi=yaw[j]+0.025f*rsX;
        double t=phi*6.2831855f;
        double sn=sin(t),cs=cos(t);
        C3DVector& a=vec(0xb8);
        double x=a.X*cs+a.Y*sn,y=a.Y*cs-a.X*sn,z=a.Z*cs;
        double len=sqrt(x*x+y*y+z*z);x/=len;y/=len;z/=len;
        float px=float(1+x*field(0xa8)),py=float(-2+y*field(0xa8)),pz=float(6.5+z*field(0xa8));
        callsToObserved=callsToTools=callsToNormalise=callsToRotate=0;
        reinterpret_cast<NCameraModes::CFirstPerson*>(modeWords)->NCameraModes::CFirstPerson::Update();
        assert(callsToObserved==1 && callsToTools==1 && callsToNormalise==2 && callsToRotate==1);
        assert(near(field(0xcc),rsX) && near(field(0xd0),rsY) && near(field(0xc4),theta) && near(field(0xc8),phi));
        checkVec(beforePitch,float(x),float(y),float(z)); checkVec(pitchAxis,float(y),float(-x),0);
        assert(near(observedPitch,theta));
        checkVec(vec(0x54),px,py,pz); checkVec(vec(0x10),px+2.0f/7,py+3.0f/7,pz+6.0f/7);
    }
    puts("00873690_TEST PASS");
    return 0;
}
