#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00699670.cpp"
#else
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
// Retail: 0x00699670, 761 bytes.

#define FABLE_RETAIL_CGAMECAMERAMANAGER_HEIGHTLIMITS_PASS24
#define FABLE_RETAIL_CAMERA_HEIGHT_GETTERS_PASS32
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SCRIPTEDCONTROL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_EARTHQUAKE_PASS26
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GROUNDFACENORMAL
#define FABLE_RETAIL_CWORLDMAP_PASS22_WATERHEIGHT
#define FABLE_RETAIL_CWORLDMAP_THEMEMINCAMERASIZEZOFFSET
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_GETPOSITION_INLINE
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_PASS22_LOS
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_IS_THING_ALIVE
#include "fable_string.h"
#include "engine/CThingGameObject.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CGameCameraManager.h"
#include "engine/CCameraManagerDef.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/ThingAlive.h"
#include "engine/GFCos.h"
#include "fable_assert.h"

#endif

// CGameCameraManager grants its Update member access to the private height routine.
void CGameCameraManager::Update() { UpdateHeightLimits(); }
template<class T> union Storage { unsigned long align; unsigned char bytes[sizeof(T)]; T* get() {return reinterpret_cast<T*>(bytes);} };
template<class T> static T& field(void* data,unsigned offset) {return *reinterpret_cast<T*>(static_cast<char*>(data)+offset);}
static Storage<CGameCameraManager> managerStore;
static Storage<CThingGameObject> targetStore, vehicleStore;
static Storage<CWorld> worldStore;
static Storage<CWorldMap> mapStore;
static Storage<NCameraModes::CBase> modeStore;
static Storage<CCameraManagerDef> defStore;
static unsigned calls,grounds,lookups,worldReads,things,los,checks,cases,errors;
static unsigned passMask,blockedMask,vehicleMode,hasMode;
static float normalZ[2],ground[2],theme[2],water[2],hit[2];
static C3DVector sampled[2]; static void* worldTable[14]; static void* thingTable[40];
static void check(bool ok) {++checks;if(!ok){if(errors<5)printf("case %u check %u failed\n",cases,checks);++errors;}}
static bool samePoint(const C3DVector& a,const C3DVector& b){return a.X==b.X && a.Y==b.Y && a.Z==b.Z;}
static const CWorldMap& __fastcall peekWorld(const CWorld* self,void*) {check(self==worldStore.get());++worldReads;return *mapStore.get();}
static const CThing* __fastcall standingOn(const CThingGameObject* self,void*) {check(self==targetStore.get()); ++things; return vehicleMode ? vehicleStore.get() : 0;}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    check(this==reinterpret_cast<CBaseIntelligentPointer*>(managerStore.bytes+0x100));++lookups;return targetStore.get();
}
const C3DVector& CThing::GetPos() const {check(this==targetStore.get());return sampled[0];}
C3DVector CWorldMap::GetGroundFaceNormalAt(const C3DVector& p) const {
    unsigned i=calls++;check(i<2 && this==mapStore.get() && samePoint(p,sampled[i<2?i:0]));return C3DVector(0,0,normalZ[i<2?i:0]);
}
float CWorldMap::GetGroundSizeZAt(const C3DVector& p) const {++grounds;check(this==mapStore.get() && samePoint(p,sampled[calls-1]));return ground[calls-1];}
float CWorldMap::GetThemeMinCameraSizeZOffsetAt(const C3DVector& p) const {check(this==mapStore.get() && samePoint(p,sampled[calls-1]));return theme[calls-1];}
float CWorldMap::GetWaterSizeZAt(const C3DVector& p) const {check(this==mapStore.get() && samePoint(p,sampled[calls-1]));return water[calls-1];}
bool NCameraModes::CTools::IsLineOfSight(const std::vector<const CThing*>& ignored,const C3DVector& from,const C3DVector& to,
    C3DVector& collision,C3DVector& normal,float& radius,const CThing** object,ELOSTest flags,bool flag) const {
    ++los; unsigned i=calls-1;
    check(this==reinterpret_cast<NCameraModes::CTools*>(managerStore.bytes+0x78));
    check(ignored.size()==(vehicleMode==1?1U:0U));if(vehicleMode==1 && ignored.size())check(ignored[0]==vehicleStore.get());
    check(flags==TEST_THINGS && !flag && samePoint(from,sampled[i]) && to.X==from.X && to.Y==from.Y && to.Z==0);
    collision=C3DVector(from.X,from.Y,hit[i]);normal=C3DVector(0,0,1);radius=0;*object=0;return !(blockedMask & (1U<<i));
}
static void run(unsigned testSlope, unsigned samples, unsigned block, unsigned vehicle, unsigned mode,unsigned terrain) {
    CGameCameraManager* mgr=managerStore.get();CCameraManagerDef* def=defStore.get();
    sampled[0]=C3DVector(4,-3,5);sampled[1]=mode ? C3DVector(-17,8,-1) : sampled[0];
    field<C3DVector>(modeStore.get(),0x54)=sampled[1];
    field<NCameraModes::CBase*>(mgr,0x98)=mode ? modeStore.get() : 0;
    field<CCameraManagerDef*>(mgr,0x134)=def;
    field<CWorld*>(mgr,0x74)=worldStore.get();
    field<void**>(worldStore.get(),0)=worldTable; field<void**>(targetStore.get(),0)=thingTable;
    field<unsigned char>(vehicleStore.get(),0x91)=vehicle==2?1:0;
    def->BaseHeightToKeepAboveFlatLandscape=1.5f;def->BaseHeightToKeepAboveWater=4.0f;
    def->MaxHeightRelativeToGround=(terrain&1)?3.5f:9.0f;
    def->AngleBetweenGroundNormalAndVerticalForLandscapeToBeConsideredNotFlat=testSlope ? 0.0f : 90.0f;
    vehicleMode=vehicle;blockedMask=block;lookups=worldReads=things=grounds=los=calls=0;++cases;
    float expectedMin=5.0f,expectedMax=5.0f+def->MaxHeightRelativeToGround;unsigned accepted=0;
    for(unsigned i=0;i<2;++i) {
        normalZ[i]=(samples&(1U<<i)) ? 1.0f:-1.0f;ground[i]=static_cast<float>(terrain%3)*7-3+i;
        theme[i]=static_cast<float>(int((terrain/3)%3)-1)*4;water[i]=static_cast<float>(int((terrain/9)%3)-1)*8+ground[i];hit[i]=static_cast<float>((terrain/27)%3)*9-5;
        if(testSlope || normalZ[i]<0)continue;
        ++accepted;float mesh=(block&(1U<<i))?hit[i]:ground[i];float t=ground[i]+theme[i];float highest=(mesh>t)?mesh:t;
        float low=highest>water[i]?highest+def->BaseHeightToKeepAboveFlatLandscape:water[i]+def->BaseHeightToKeepAboveWater;
        if(low>expectedMin)expectedMin=low;float high=low+def->MaxHeightRelativeToGround;if(high>expectedMax)expectedMax=high;
    }
    mgr->CGameCameraManager::Update();
    check(calls==2 && lookups==2 && things==1 && worldReads==1 && grounds==accepted && los==accepted);
    check(field<float>(mgr,0xf8)==expectedMin && field<float>(mgr,0xfc)==expectedMax);
}
bool __fastcall GFAssertFailed(const char*,const char*,const char*,unsigned long) { abort(); }
int __cdecl main() {
    worldTable[13]=reinterpret_cast<void*>(&peekWorld);thingTable[39]=reinterpret_cast<void*>(&standingOn);
    for(unsigned s=0;s<2;++s)for(unsigned m=0;m<4;++m)for(unsigned k=0;k<4;++k)
        for(unsigned v=0;v<3;++v)for(unsigned c=0;c<2;++c)for(unsigned t=0;t<81;++t)run(s,m,k,v,c,t);
    printf("00699670_TEST %s\n%u cases, %u checks\n",errors?"FAIL":"PASS",cases,checks);return errors!=0;
}
