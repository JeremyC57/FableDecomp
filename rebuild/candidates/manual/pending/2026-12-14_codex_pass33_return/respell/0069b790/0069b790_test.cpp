#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_HEIGHTLIMITS_PASS24
#define FABLE_RETAIL_CGAMECAMERAMANAGER_UPDATETRANSITIONS
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SCRIPTEDCONTROL
#define FABLE_RETAIL_NCAMERAMODES_CBASE_FRAMEUPDATE
#define FABLE_RETAIL_CAMERA_UPDATE_PASS33
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CONST_ACCESSORS
#define FABLE_RETAIL_CGAMECAMERAMANAGER_EARTHQUAKE_PASS26
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_SCAN_THINGS_PASS30
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_ROLLING_AVERAGE
#define FABLE_RETAIL_CAMERA_TOOLS_FRAME_PASS33
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_ORIGINAL_FOUR_COORD_CTOR
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CGameCameraManager.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_None.h"
#include "engine/CThingGameObject.h"
#include "engine/NCameraModes_CBase.h"

typedef CIntelligentPointer<const CThing> Handle;
typedef std::vector<Handle> Scan;
static unsigned trace, calls;
static long px,py;
static void* search;
static void* tools;
static void* active;
static CBaseObjectPointer* refs;
static void step(unsigned index) {
    assert(index==trace+1); trace=index;
}
#ifndef FABLE_PASS33_CAMERA_NATIVE
inline CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() { if(PData) --PData->refcount; }
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const { return PData ? PData->object : 0; }
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* p) {
    if(PData) --PData->refcount;
    PData=p ? refs : 0;
    if(PData) ++PData->refcount;
}
template Handle* std::vector<Handle>::erase(Handle*,Handle*);
#endif

inline void CGameCameraManager::UpdatePrepareFlags() { step(1); }
inline void CGameCameraManager::UpdateTransitions() { step(2); }
inline void CGameCameraManager::UpdateCleanupFlags() { step(3); }
inline void CGameCameraManager::UpdateHeightLimits() {
    step(4);
    assert(memcmp(&OldCamera,&Camera,sizeof(Camera))==0);
}
inline void NCameraModes::CBase::FrameUpdate() { assert(this==active); step(6); }
inline void CGameCameraManager::UpdateCreatureControlAngleXY() { step(7); }
inline void CGameCameraManager::UpdateRightStickLookAround() { step(8); }
inline void CGameCameraManager::UpdateEarthquake() { step(9); }
#ifndef FABLE_PASS33_CAMERA_NATIVE
inline void NCameraModes::CTools::FrameUpdate() { assert(this==tools); step(5); }
#endif
inline void CGameCameraManager::CameraValidationCheck() {
    if (trace==0) {
        UpdatePrepareFlags();
        UpdateTransitions();
        UpdateCleanupFlags();
        UpdateHeightLimits();
#ifndef FABLE_PASS33_CAMERA_NATIVE
        CamTools.FrameUpdate();
#else
        step(5);
#endif
        CurrentMode->FrameUpdate();
        UpdateCreatureControlAngleXY();
        UpdateRightStickLookAround();
        UpdateEarthquake();
    }
    step(10);
    reinterpret_cast<unsigned char*>(&Camera)[0x24]^=1;
}
#ifdef FABLE_PASS33_CAMERA_NATIVE

template<class T,class C,class F> void CThingSearchTools::GetAllThingsInRoughArea(
    const C2DBoxI& area, const F&, C& out) const
{
    step(5);
    assert(this==search && out.empty() && refs->refcount==0);
    assert(static_cast<void*>(&out)==static_cast<unsigned char*>(tools)+4);
    const long* p=reinterpret_cast<const long*>(&area);
    assert(p[0]==px-10 && p[1]==py-10 && p[2]==px+10 && p[3]==py+10);
    ++calls;
}
template void CThingSearchTools::GetAllThingsInRoughArea<const CThingGameObject>(
    const C2DBoxI&,const CThingFilter_None&,Scan&) const;
#endif

int main()
{
    unsigned manager[96]={0}, mode[8]={0}, world[16]={0}, searchData[8]={0};
    unsigned char* bytes=reinterpret_cast<unsigned char*>(manager);
    CGameCameraManager* owner=reinterpret_cast<CGameCameraManager*>(manager);
    tools=bytes+0x78; active=mode; search=searchData;
    *reinterpret_cast<void**>(tools)=owner;
    *reinterpret_cast<void**>(bytes+0x74)=world;
    *reinterpret_cast<void**>(bytes+0x98)=mode;
    *reinterpret_cast<void**>(world+8)=search;
    NCameraModes::CTools* list=static_cast<NCameraModes::CTools*>(tools);
    trace=0;
    owner->CameraValidationCheck();
    assert(trace==10);
    for(unsigned trial=0; trial<8192; ++trial) {
        unsigned target[48]={0}, item[2]={0}, memory[32]={0};
        CBaseObjectPointer observed, record;
        observed.object=reinterpret_cast<CBaseObject*>(target); observed.refcount=1;
        record.object=reinterpret_cast<CBaseObject*>(item); record.refcount=0; refs=&record;
        *reinterpret_cast<CBaseObjectPointer**>(item+1)=refs;
        *reinterpret_cast<CBaseObjectPointer**>(bytes+0x104)=trial%3 ? &observed : 0;
        reinterpret_cast<unsigned char*>(target)[0x91]=trial%3==1 ? 1 : 2;
        bytes[0xb0]=(trial/3)%2;
        bool cut=bytes[0xb0]!=0;
        float x=(long(trial%211)-105)*0.75f, y=(long(trial%197)-98)*-1.25f;
        memcpy(bytes+4,&x,4); memcpy(bytes+8,&y,4);
        px=(long)x; py=(long)y;
        unsigned char original[56]; memcpy(original,bytes+4,sizeof original);
        memset(bytes+0x3c,0x55,sizeof original);
        Handle* first=reinterpret_cast<Handle*>(memory);
        const unsigned count=trial%17;
        for(unsigned k=0;k<count;++k) {
            new(first+k) Handle;
            first[k].SetPItem(record.object);
            assert(first[k].GetPItem()==record.object);
        }
        Handle** range=reinterpret_cast<Handle**>(bytes+0x7c);
        range[0]=first; range[1]=first+count; range[2]=first+16;
        calls=0;
        bool live=trial%3==2;
        trace=0;
        owner->CGameCameraManager::Update();
        assert(trace==(live ? 10u : 0u));
        assert((bytes[0xb0]!=0)==(live ? false : cut));
        assert(memcmp(bytes+0x3c,live && cut ? bytes+4 : original,56)==0);
#ifdef FABLE_PASS33_CAMERA_NATIVE
        bool scanned=live;
#else
        bool scanned=false;
#endif
        assert(calls==(scanned ? 1u : 0u));
        assert(range[0]==first && range[2]==first+16);
        assert(range[1]==first+(scanned ? 0 : count));
        for(Handle* i=first;i!=range[1];++i) i->~Handle();
        assert(record.refcount==0);
    }
    printf("0069b790_TEST PASS 8192 camera states\n");
    return 0;
}
