// C32X test port (bucket B -> repo contract): the repo verifier links this test with the row object only, and a test carries no linker
// pragma. Three changes to Codex's text, nothing else:
// (1) FABLE_TEST_LINK_SUBJECT: the row's declarations come from the shared headers instead of Codex's file name "007aa880.cpp".
// (2) Codex's linker alias for the private member becomes a member pointer taken through an explicit instantiation (C++ 14.7.2/8: access
//     is not checked there), so Validate calls ?IsValidTeleportPos@CTCAssassinRush@@AAE... directly.
// (3) Codex's second part, exerciseCaller() from its respell directory, tests the caller 0x007AA9E0 (GetValidTeleportPos) and needs that
//     object and four other landed objects linked by alias; it is dropped here. 0x007AA9E0 keeps its own landed test. All 1024 cases of this
//     row's own loop and its checks are unchanged.
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_ASSASSIN_RUSH_TELEPORT_PASS32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS_FIRST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_STATTYPE
#define FABLE_RETAIL_CPHYSICSCOLLIDERESPONSE_CTOR
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_NOINLINE_PASS27
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#include "engine/C3DVector.h"
#include "engine/C2DBoxI.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPhysicsCollideResponse.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CTCMapwho.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_None.h"
#include "engine/CWorldMap.h"
#include "engine/CTCAssassinRush.h"


#ifndef FABLE_TEST_LINK_SUBJECT
#include "007aa880.cpp"
#endif
typedef bool (CTCAssassinRush::*ValidTeleportMember)(const C3DVector&, const C3DVector&, const CWorldMap&, const CTCPhysicsBase*, float);
struct ValidTeleportTag { friend ValidTeleportMember GetMember(ValidTeleportTag); };
template<ValidTeleportMember Member> struct ValidTeleportAccess {
    friend ValidTeleportMember GetMember(ValidTeleportTag) { return Member; }
};
template struct ValidTeleportAccess<&CTCAssassinRush::IsValidTeleportPos>;
static bool Validate(CTCAssassinRush* self, void*, const C3DVector& target, const C3DVector& teleport, const CWorldMap& map,
                     const CTCPhysicsBase* body, float radius) {
    return (self->*GetMember(ValidTeleportTag()))(target, teleport, map, body, radius);
}
#include <stdio.h>
#include <stdlib.h>
template<class T> static T& field(void* p,unsigned off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p)+off);
}
static unsigned id, queries, searches, touches, hits,seen;
static long tileX,tileY,radius;
static unsigned flagBits,count,blocking,callerAttempts,failFirst;
static bool exerciseOwner;
static const CWorldMap* world;
static const CTCPhysicsBase* physics;
static const CTCBase* trap;
static const C3DVector *from,*to;
static CThing* found[3];static CTCPhysicsBase* bodies[3];
static unsigned searchObject[64];
static void check(bool ok,int step) {
    if (!ok) {printf("case %u, invariant %d\n",id,step);exit(1);}
}
static long __fastcall MapNo(const CWorldMap* self,void*,const C3DVector& pos) {
    if(exerciseOwner) {++callerAttempts;to=&pos;tileX=long(pos.X);tileY=long(pos.Y);}
    check(self==world && &pos==to,1);++queries;return 7;
}
static bool __fastcall Loaded(const CWorldMap* self,void*,long map) {
    check(self==world && map==7,2);++queries;return exerciseOwner?callerAttempts>failFirst:(flagBits&1)!=0;
}
bool CWorldMap::IsPosPassable(const C2DCoordI& pos) const {
    check(this==world && pos.X==tileX && pos.Y==tileY,3);++queries;return (flagBits&2)!=0;
}
const CThingSearchTools& CTCBase::PeekThingSearchTools() const {
    check(this==trap,4);return *reinterpret_cast<CThingSearchTools*>(searchObject);
}
static unsigned mapStorage[13], searchEntries[3][32];
static NThingMap::CMapwhoNode nodes[3];
static NThingMap::CThingMapCell cell;
static NThingMap::CThingMap* mapSlot;
static NThingMap::CThingMapCell* cellStorage[3];
static NThingMap::CMapwhoLevelInfo level;
unsigned long CThingSearchTools::NoLookups, CThingSearchTools::NoThingsScanned, CThingSearchTools::SearchID;
long NThingMap::MaxLayers=1;
const NThingMap::CLayerInfo NThingMap::LayerInfo[1]={};
void CThingSearchTools::GetAllThingMapsInArea(const C2DBoxI& area, std::vector<NThingMap::CThingMap*>& maps) const {
    check(this==reinterpret_cast<CThingSearchTools*>(searchObject) && maps.empty(),5);
    check(area.TLX==tileX-radius && area.TLY==tileY-radius && area.BRX==tileX+radius && area.BRY==tileY+radius,6);
    ++searches;
    maps.push_back(mapSlot);
}
C2DBoxI CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap& map, const C2DBoxI& area) const {
    check(&map==mapSlot && area.TLX==tileX-radius && area.BRY==tileY+radius,13);
    C2DBoxI local;
    local.TLX=0; local.TLY=0; local.BRX=1; local.BRY=1;
    return local;
}
static bool __fastcall Collision(const CTCPhysicsBase* self,void*,const CTCPhysicsBase& other,
                                 const C3DVector& start,const C3DVector& dest,CPhysicsCollideResponse& response) {
    check(self==physics && &start==from && &dest==to && response.Friction==1.0f,7);
    unsigned i=0;while(i<3 && bodies[i]!=&other)++i;
    check(i<3 && (flagBits&(4u<<i)),8);++touches;seen|=1u<<i;
    return i==blocking;
}
struct Component {ETCInterfaceType type;CTCBase* value;};
int main() {
    mapSlot=reinterpret_cast<NThingMap::CThingMap*>(mapStorage);
    field<void*>(searchObject,0x0c)=&mapSlot;
    field<void*>(searchObject,0x10)=&mapSlot;
    field<void*>(searchObject,0x14)=&mapSlot+1;
    field<void*>(mapStorage,4)=&level;field<void*>(mapStorage,0x14)=cellStorage;
    cellStorage[0]=&cell;cellStorage[1]=cellStorage[2]=&cell+1;
    level.Extents.X=level.Extents.Y=1;
    unsigned accepted=0,narrow=0;
    for (unsigned f=0;f<32;++f) for (unsigned length=0;length<=3;++length)
    for (unsigned stop=0;stop<=3;++stop) for (unsigned coord=0;coord<4;++coord) {
        unsigned instance[64]={0},worldObj[128]={0},physicsObj[128]={0},candidates[3][128]={0},phys[3][128]={0};
        Component tc[3];void* wt[20]={0},*pt[96]={0};
        wt[16]=(void*)MapNo;wt[10]=(void*)Loaded;pt[90]=(void*)Collision;
        field<void*>(worldObj,0)=wt;field<void*>(physicsObj,0)=pt;
        world=reinterpret_cast<CWorldMap*>(worldObj);physics=reinterpret_cast<CTCPhysicsBase*>(physicsObj);
        trap=reinterpret_cast<CTCBase*>(instance);flagBits=f;blocking=stop;count=length;
        cell.PFirstNode=length?nodes:0;
        for(unsigned i=0;i<3;++i) {
            nodes[i].PMapwho=reinterpret_cast<CTCMapwho*>(searchEntries[i]);
            nodes[i].PNext=i+1<length?nodes+i+1:0;
            field<unsigned>(searchEntries[i],0x4c)=0;
            field<void*>(searchEntries[i],4)=candidates[i];
            bodies[i]=reinterpret_cast<CTCPhysicsBase*>(phys[i]);found[i]=reinterpret_cast<CThing*>(candidates[i]);
            tc[i].type=TCI_PHYSICS;tc[i].value=reinterpret_cast<CTCBase*>(phys[i]);
            field<unsigned>(candidates[i],0x20)=(f&(4u<<i))?(1u<<TCI_PHYSICS):0;
            field<void*>(candidates[i],0x44)=&tc[i];field<void*>(candidates[i],0x48)=&tc[i]+1;
        }
        C3DVector target(-2,1,6),teleport(coord&1?-4.75f:3.5f,coord&2?2.99f:-2.75f,7.f);
        float safeRadius=coord==0?0.f:coord==1?.99f:coord==2?2.f:3.9f;
        tileX=long(teleport.X);tileY=long(teleport.Y);radius=long(safeRadius);
        from=&target;to=&teleport;queries=searches=touches=seen=0;
        bool landed=(f&3)==3,collided=false;
        unsigned expectedTouches=0,expectedSeen=0;
        if(landed) for(unsigned j=0;j<length;++j) if(f&(4u<<j)) {
            ++expectedTouches;expectedSeen|=1u<<j;
            if(j==stop){collided=true;break;}
        }
        bool actual=Validate(reinterpret_cast<CTCAssassinRush*>(instance),0,target,teleport,*world,physics,safeRadius);
        check(actual==(landed&&!collided),9);
        check(queries==2+unsigned(bool(f&1)) && searches==unsigned(landed),10);
        check(touches==expectedTouches && seen==expectedSeen,11);
        ++id;accepted+=actual;narrow+=touches;hits+=collided;
    }
    check(accepted && hits && narrow>hits,12);
    printf("%u cases, %u accepted, %u collision calls, %u blocked\n007aa880_TEST PASS\n",id,accepted,narrow,hits);
    return 0;
}