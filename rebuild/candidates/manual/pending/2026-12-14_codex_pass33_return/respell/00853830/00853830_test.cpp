#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FOCAL
#include "fable_compiler.h"
#define FABLE_RETAIL_C3DVECTOR_ADD_NAMED_RESULT
#include "rebuild_abi.h"
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#include "engine/GFSin.h"
#include "engine/GFCos.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_CAMERAFOCALPOS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CScriptModuleOpenChest.h"


const double TWO_PI = 6.283185482025146484375;
typedef NCameraModes::CScriptModuleOpenChest Module;
typedef NGraphicAppearance::CTCGraphicAppearance Appearance;
template<class T> union Image {
    double align;
    unsigned char data[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(data); }
    template<class U> void set(unsigned offset, U value) {
        assert(offset + sizeof(value) <= sizeof(data));
        memcpy(data+offset, &value, sizeof(value));
    }
};
static Image<Module> module;
static Image<NCameraModes::CBase> camera;
static Image<CThing> creature, chest;
static Image<Appearance> appearance;
static unsigned hits, path;
static C3DVector expectedFocal;
#ifndef FABLE_TEST_LIVE_CHEST
CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    return PData ? PData->object : 0;
}
C3DVector Appearance::GetCameraFocalPos(float time) const
{
    assert(this==appearance.get() && time==1 && !hits);
    ++hits;
    return expectedFocal;
}
#else
#include "fable_string.h"
CCharString::CCharString() {}
CCharString::~CCharString() {}
extern const CCharString CAMERA_FOCAL_POSITION_NAME = CCharString();
extern const CCharString MAIN_FOCAL_POSITION_NAME = CCharString();
bool Appearance::GetHelperPoint(const CCharString& id, long index, unsigned long flags,
                                C3DVector& out, float time) const
{
    assert(this==appearance.get() && time==1 && !index && flags==4);
    assert(&id==(hits ? &MAIN_FOCAL_POSITION_NAME : &CAMERA_FOCAL_POSITION_NAME));
    out=expectedFocal;
    return hits++ == path;
}
C3DVector Appearance::GetFocalPos(float time) const
{
    assert(this==appearance.get() && time==1 && hits==2 && path==2);
    ++hits;
    return expectedFocal;
}
#endif
static void checkPosition(int offset,double x,double y,double z)
{
    float actual[3];
    memcpy(actual,camera.data+offset,sizeof(actual));
    assert(fabs(actual[0]-x)<0.0001 && fabs(actual[1]-y)<0.0001 && fabs(actual[2]-z)<0.0001);
}
int main()
{
    CBaseObjectPointer refs[2];
    module.set(0x38,camera.get());
    creature.set(0x64,appearance.get());
    for (unsigned n=0;n!=12288;++n) {
        memset(camera.data,0,sizeof(camera.data));
        unsigned first=n%4, second=(n/4)%4;
        refs[0].object=first==1 ? 0 : chest.get();
        refs[1].object=second==1 ? 0 : creature.get();
        refs[0].refcount=refs[1].refcount=4;
        chest.data[0x91]=first==2 ? 1 : 2;
        creature.data[0x91]=second==2 ? 1 : 2;
        module.set(0x60,first ? &refs[0] : 0);
        module.set(0x58,second ? &refs[1] : 0);
        float theta=(int(n/48)-128)/64.0f, radius=(n%13)*0.25f, height=(n%31)-12.0f;
        float steps[]={theta,radius,height,0.25f,-0.125f,0.5f};
        memcpy(module.data+0x70,steps,sizeof(steps));
        module.set(0x64,C3DVector(3,2,-4));
        module.set(0x88,C3DVector(1,-2,3));
        module.set(0x94,C3DVector(-2,1,4));
        expectedFocal=C3DVector((float)n,theta,-radius);
        hits=0; path=(n/16)%3;
        module.get()->Module::Update();
        if(first==3 && second==3) {
#ifdef FABLE_TEST_LIVE_CHEST
            assert(hits==path+1);
#else
            assert(hits==1);
#endif
            double s=sin(theta*TWO_PI), c=cos(theta*TWO_PI);
            checkPosition(0x54,3+radius*(s-2*c),2+radius*(c-2*s),height-4+radius*(3*s+4*c));
            checkPosition(0x10,n,theta,-radius);
            for (int j=0;j<3;++j) steps[j]+=steps[j+3];
        } else {
            assert(!hits);
            checkPosition(0x54,0,0,0);
            checkPosition(0x10,0,0,0);
        }
        assert(!memcmp(module.data+0x70,steps,sizeof(steps)));
#ifdef FABLE_TEST_LIVE_CHEST
        assert(refs[0].refcount==4u-(first==1));
        assert(refs[1].refcount==4u-(first==3 && second==1));
#endif
    }
    puts("00853830_TEST PASS 12288 camera cases");
}
