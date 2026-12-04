#define FABLE_RETAIL_C3DVECTOR_NONZERO_SQUARED_XYZ
#define FABLE_RETAIL_SCRIPT_MODULE_SPLINE_UPDATE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULESPLINE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
#define FABLE_RETAIL_PROJECTILE_SETFOV_PASS28
#include "engine/CThing.h"
#include "engine/NCameraModes_CScriptModuleBase.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/CTCCameraPointScriptedSpline.h"
#include "engine/ThingAlive.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned long module_data[sizeof(NCameraModes::CScriptModuleSpline)/4+1], owner_data[sizeof(NCameraModes::CBase)/4+1];
static unsigned long point_data[(sizeof(CThing)+3)/4], spline_data[(sizeof(CTCCameraPointScriptedSpline)+3)/4];
static unsigned long item[2];
static unsigned calls, point_reads, origin_reads, origin_mode;
static unsigned long origin_data[(sizeof(CThing)+3)/4];
static bool absent, finish_now, zero;
static unsigned seed;
static void require(bool ok) { if (!ok) abort(); }
template<class T> static void set(void* base,unsigned offset,T value) { memcpy(static_cast<char*>(base)+offset,&value,sizeof(value)); }
template<class T> static T get(void* base,unsigned offset) { T value;memcpy(&value,static_cast<char*>(base)+offset,sizeof(value));return value; }
extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    const char* me=static_cast<const char*>(static_cast<const void*>(this));
    if (me==reinterpret_cast<const char*>(module_data)+4) {
        ++point_reads;
        return absent?0:reinterpret_cast<CBaseObject*>(point_data);
    }
    require(me==reinterpret_cast<const char*>(module_data)+12); ++origin_reads;
    return origin_mode==0?0:reinterpret_cast<CBaseObject*>(origin_data);
}
float CTCCameraPointScriptedSpline::UpdateCameraParams(float index,C3DVector& pos,C3DVector& dir,float& fov,float& roll,bool& done,const C3DVector* origin,const CRightHandedSet* axes) {
    require(this==reinterpret_cast<CTCCameraPointScriptedSpline*>(spline_data) && index==seed+0.5f);
    require(static_cast<const void*>(origin)==reinterpret_cast<const char*>(module_data)+0x14);
    require(static_cast<const void*>(axes)==reinterpret_cast<const char*>(module_data)+0x20); ++calls;
    pos=C3DVector(float(seed),-4.0f,2.0f);dir=C3DVector(zero?0.0f:3.0f,zero?0.0f:4.0f,0.0f);
    done=finish_now;fov=seed+3.0f;roll=seed-4.0f;return index+1.0f;
}
// Fixture support for the normalization dependency used by both leaves.
C3DVector& C3DVector::AccurateNormalise()
{
    const float magnitude = sqrt(X * X + Y * Y + Z * Z);
    X /= magnitude;
    Y /= magnitude;
    Z /= magnitude;
    return *this;
}
int main() {
    unsigned total=0;
    for(seed=1;seed<=16;++seed) for(unsigned state=0;state<5;++state)
        for(unsigned flags=0;flags<8;++flags) for(origin_mode=0;origin_mode<6;++origin_mode) {
        memset(module_data,0,sizeof(module_data));memset(point_data,0,sizeof(point_data));memset(spline_data,0,sizeof(spline_data));memset(owner_data,0,sizeof(owner_data));
        calls=point_reads=origin_reads=0;absent=state==0;finish_now=(flags&1)!=0;zero=(flags&2)!=0;const bool self=(flags&4)!=0;
        set(module_data,0x38,owner_data);set(module_data,0x4c,seed+0.5f);set(module_data,0x59,state==3);
        set(point_data,0x91,static_cast<unsigned char>(state==1));set(point_data,0x24,static_cast<unsigned long>(state>=3?0x80000000UL:0));
        set(origin_data,0x91,static_cast<unsigned char>(origin_mode==1));
        // Forward x Up supplies an x-axis plane normal for modes 3 through 5.
        set(module_data,0x20+8,1.0f);
        set(module_data,0x2c+4,origin_mode>=3?1.0f:0.0f);
        set(module_data,0x14,float(seed)+(origin_mode==4?6.0f:origin_mode==5?-6.0f:0.0f));
        item[0]=TCI_CAMERA_POINT;item[1]=reinterpret_cast<unsigned long>(spline_data);
        set(point_data,0x44,item);set(point_data,0x48,item+2);set(point_data,0x4c,item+2);set(spline_data,0x14,self);
        reinterpret_cast<NCameraModes::CScriptModuleSpline*>(module_data)->NCameraModes::CScriptModuleSpline::Update();
        const bool active=state==4;
        require(calls==(active?1u:0u)); require(origin_reads==(active?(origin_mode==0?1u:2u):0u));
        require(point_reads==(state<2?1u:2u));require(get<bool>(module_data,0x58)==(state<3 || (active&&finish_now&&self)));
        require(get<bool>(module_data,0x59)==(state<4 || finish_now));
        require(get<float>(module_data,0x4c)==seed+(active?1.5f:0.5f));
        if(active) {
            require(get<float>(module_data,0x50)==seed+3.0f && get<float>(module_data,0x54)==seed-4.0f);
            require(get<float>(owner_data,0x54)==float(seed) && get<float>(owner_data,0x58)==-4 && get<float>(owner_data,0x5c)==2);
            float step=(origin_mode==4 && !zero)?10.0f:1.0f;
            float px=float(seed)+(zero?0.0f:0.6f*step),py=-4.0f+(zero?0.0f:0.8f*step);
            require(fabs(get<float>(owner_data,0x10)-px)<0.0001f && fabs(get<float>(owner_data,0x14)-py)<0.0001f && get<float>(owner_data,0x18)==2.0f);
            require(get<float>(owner_data,0x84)==seed+3.0f && get<float>(owner_data,0x88)==seed-4.0f);
        } else require(!get<float>(owner_data,0x84));
        ++total;
    }
    printf("00854180_TEST PASS 00853320_TEST PASS %u spline/focal-plane/zero-direction/virtual-origin cases\n",total);return 0;
}