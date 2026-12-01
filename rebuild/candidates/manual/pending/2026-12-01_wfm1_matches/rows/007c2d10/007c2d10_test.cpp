// Run the original shared search and predicate on real STLport storage.
// These two opaque engine services only supply identity to the search object's constructor.
class FixtureWorld {};
class FixtureThingManager {};
#define CWorldMap FixtureWorld
#define CThingManager FixtureThingManager
#define FABLE_ONHIT_TEST_ACCESS
#define FABLE_RETAIL_CTCPHYSICSBASE_ORIGINAL_CTOR_PASS23
// Leaf: ??$GetAllThingsInRoughArea@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@V?$CFilter_Bind3@VCThingFilter_IsNot@@VCThingFilter_ShotsToCheckForCollisionWith@?A0xd8a2d73f@@VCThingFilter_SolidToThing@@@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABV?$CFilter_Bind3@VCThingFilter_IsNot@@VCThingFilter_ShotsToCheckForCollisionWith@?A0xd8a2d73f@@VCThingFilter_SolidToThing@@@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// The shot-definition TU scans all overlapping mapwho cells and appends each eligible thing once.
// Inline-budget: retail expands both filter operators in the search, keeps their exact copies at
// 0x007BEB40 and 0x007C2800, and calls the vector overflow member at 0x00436AC0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_TCDRIVER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_SHOT_COLLISION_PASS30
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_NCREATUREMODE_QUERIES
#include "engine/CThing.h"
#include "engine/C2DBoxI.h"
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind3.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/CThingFilter_SolidToThing.h"
#include "engine/CThingFilter_ShotsToCheckForCollisionWith.h"

typedef CFilter_Bind3<CThingFilter_IsNot, CThingFilter_ShotsToCheckForCollisionWith,
                      CThingFilter_SolidToThing> ShotCollisionFilter;

template void CThingSearchTools::GetAllThingsInRoughArea<CThing, std::vector<CThing*>, ShotCollisionFilter>(
    const C2DBoxI&, const ShotCollisionFilter&, std::vector<CThing*>&) const;


#include "engine/CRightHandedSet.h"
#include "engine/C2DVector.h"
#include <stdio.h>
#include <stdlib.h>

static void require(bool condition) {
    if (!condition) { puts("007c2d10_TEST FAIL"); exit(1); }
}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBaseObject::CBaseObject() {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
void CClass::Save(CCharString&) { abort(); }
CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString() {}
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing) {}
CTCBase::~CTCBase() {}
CTCMapwho::CTCMapwho(CThing& thing) : CTCBase(thing) { SetSearchID(0); }
CTCMapwho::~CTCMapwho() {}
CTCDriverBase::CTCDriverBase(CThing& thing) : CTCBase(thing) {}
CTCPhysicsBase::CTCPhysicsBase(CThing& thing) : CTCBase(thing) {}
CTCPhysicsBase::~CTCPhysicsBase() {}
NThingMap::CThingMap::~CThingMap() {}
CThingSearchTools::CThingSearchTools(CThingManager& manager,CWorldMap& world)
    : WorldMap(world), PThingMapManager(0), ThingManager(manager) {}
CThingSearchTools::~CThingSearchTools() {}
unsigned long CThingSearchTools::NoLookups = 0;
unsigned long CThingSearchTools::NoThingsScanned = 0;
unsigned long CThingSearchTools::SearchID = 0;

namespace NThingMap {
long MaxLayers = 2;
const CLayerInfo LayerInfo[] = {{1,0,CRGBColour(),CRGBColour()}, {2,1,CRGBColour(),CRGBColour()}};
}

class SearchFixture : public CThingSearchTools {
public:
    SearchFixture(CThingManager& manager,CWorldMap& world) : CThingSearchTools(manager,world) {}
    bool maps_empty() const { return AreaMaps.empty(); }
};
class FixtureThing : public CThing {
public:
    void set(CTCPhysicsBase* physics, CTCDriverBase* driver, unsigned long flags) {
        PhysicsTC=physics; PTCDriver=driver; ThingTypeFlags=flags;
    }
};

struct DecisionTrace {
    unsigned is_not,evade,interaction,collision,driver,solid;
};
static DecisionTrace trace;
static const CThing* evading;
static const CThing* observed;
static bool interacts,collides;
static ETCInterfaceType driver_kind;
static const NThingMap::CThingMap* maps[2];
static unsigned map_count,map_calls,clip_calls;
static C2DBoxI query;
static bool same_box(const C2DBoxI& box) {
    return box.TLX==query.TLX && box.TLY==query.TLY && box.BRX==query.BRX && box.BRY==query.BRY;
}
void CThingSearchTools::GetAllThingMapsInArea(const C2DBoxI& box, std::vector<NThingMap::CThingMap*>& out) const {
    require(same_box(box) && out.empty()); ++map_calls;
    for(unsigned i=0;i<map_count;++i) out.push_back(const_cast<NThingMap::CThingMap*>(maps[i]));
}
C2DBoxI CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap& map,const C2DBoxI& box) const {
    require(same_box(box) && (maps[0]==&map || maps[1]==&map)); ++clip_calls; return box;
}
bool CThingFilter_IsNot::operator()(const CThing& thing) const {
    if(&thing==observed) ++trace.is_not;
    return &Thing!=&thing;
}
CThingFilter_SolidToThing::CThingFilter_SolidToThing(const CThing& thing) : SourceThing(&thing),PTCSolidToThing(0) {}
bool CThingFilter_SolidToThing::operator()(const CThing& thing) const {
    if(&thing==observed) ++trace.solid;
    return SourceThing!=&thing;
}
bool __fastcall NCreatureMode::IsToEvadeAllHits(const CThing& thing) {
    if(&thing==observed) ++trace.evade;
    return &thing==evading;
}

class FixturePhysics : public CTCPhysicsBase {
public:
    FixturePhysics(CThing& thing): CTCPhysicsBase(thing) {}
    CCharString GetClassTypeName() const { abort(); }
    bool CanInteractWithThings() const { ++trace.interaction; return interacts; }
    bool CanCollideWithThings() const { ++trace.collision; return collides; }
};
class FixtureDriver : public CTCDriverBase {
public:
    FixtureDriver(CThing& thing): CTCDriverBase(thing) {}
    CCharString GetClassTypeName() const { abort(); }
    ETCInterfaceType GetInterfaceType() const { ++trace.driver; return driver_kind; }
};

static void init_map(NThingMap::CThingMap& map) {
    for(int layer=0;layer<2;++layer) {
        int width=2-layer;
        NThingMap::CMapwhoLevelInfo level;
        level.Size=1<<layer; level.Extents.X=level.Extents.Y=width;
        level.ScaleShift=layer; level.NoThings=0;
        map.MapwhoLevelInfo.push_back(level);
        std::vector<NThingMap::CThingMapCell> cells;
        NThingMap::CThingMapCell empty; empty.PFirstNode=0;
        for(int cell=0;cell<width*width;++cell) cells.push_back(empty);
        map.Cells.push_back(cells);
    }
}

// Unused engine virtuals are required to build native test vtables. An unexpected call fails.
void CTCBase::OnSerialise(CPersistContext&, bool) { abort(); }
void CTCBase::OnRemove() { abort(); }
void CTCBase::ConstructFromParams(const CTCParamsBase&) { abort(); }
void CTCBase::OnCreate() { abort(); }
void CTCBase::InitialActivate() { abort(); }
void CTCBase::OnInitialActivate() { abort(); }
void CTCBase::RenderUpdate(float) { abort(); }
bool CTCBase::HasFrameUpdate() const { abort(); }
void CTCBase::FrameUpdate() { abort(); }
void CTCBase::BulletTimeFrameUpdate() { abort(); }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { abort(); }
void CTCBase::Copy(const CTCBase&) { abort(); }
void CTCBase::OnDie() { abort(); }
void CTCBase::OnKill() { abort(); }
void CTCBase::OnLevelUnload() { abort(); }
void CTCBase::OnSetInLimbo(bool) { abort(); }
bool CTCBase::Validate(CCharString&) const { abort(); }
bool CTCBase::IsFreeForDeletion() const { abort(); }
bool CTCBase::IsSerialiseCreatable() const { abort(); }
bool CTCBase::IsSerialisableForHeroState() const { abort(); }
bool CTCBase::IsComponentSerialisable() const { abort(); }
bool CTCBase::IsDriver() const { abort(); }
bool CTCBase::IsCopyable() const { abort(); }
void CTCBase::GlobalUpdate(bool) { abort(); }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { abort(); }
void CTCMapwho::OnDie() { abort(); }
ETCInterfaceType CTCMapwho::GetInterfaceType() const { abort(); }
CCharString CTCMapwho::GetClassTypeName() const { abort(); }
ETCInterfaceType CTCPhysicsBase::GetInterfaceType() const { abort(); }
C2DVector CTCPhysicsBase::GetOffsetVector() const { abort(); }
C3DVector CTCPhysicsBase::GetOffsetVector3D() const { abort(); }
void CTCPhysicsBase::SetPosition(const C3DVector &) { abort(); }
void CTCPhysicsBase::ResetPosition(const C3DVector &) { abort(); }
void CTCPhysicsBase::ResetRHSet(const CRightHandedSet &) { abort(); }
void CTCPhysicsBase::SetPositionToNavigateTo(const C3DVector &) { abort(); }
void CTCPhysicsBase::SetForcedToMovePos(const C3DVector &,bool) { abort(); }
void CTCPhysicsBase::ResetMovementState() { abort(); }
void CTCPhysicsBase::EnablePhysics(bool) { abort(); }
bool CTCPhysicsBase::IsPhysicsEnabled() const { abort(); }
void CTCPhysicsBase::EnableGravity(bool) { abort(); }
bool CTCPhysicsBase::IsGravityEnabled() const { abort(); }
void CTCPhysicsBase::EnableNavigator(bool) { abort(); }
bool CTCPhysicsBase::IsNavigationEnabled() const { abort(); }
bool CTCPhysicsBase::HasNavigationLayers() const { abort(); }
void CTCPhysicsBase::SetInteractionFlags(long) { abort(); }
void CTCPhysicsBase::ReturnToDefaultInteractionFlags() { abort(); }
void CTCPhysicsBase::OnDroppedFromUpdateList() { abort(); }
void CTCPhysicsBase::OnAddedToUpdateList() { abort(); }
bool CTCPhysicsBase::IsAlwaysFacingMovementDirection() const { abort(); }
bool CTCPhysicsBase::IsAffectedByGravity() const { abort(); }
bool CTCPhysicsBase::IsAffectedByAir() const { abort(); }
bool CTCPhysicsBase::IsAffectedByWind() const { abort(); }
bool CTCPhysicsBase::IsAngledWithGround() const { abort(); }
bool CTCPhysicsBase::IsImmoveable() const { abort(); }
bool CTCPhysicsBase::IsOnAnySurface() const { abort(); }
bool CTCPhysicsBase::IsOnAnyStationarySurface() const { abort(); }
bool CTCPhysicsBase::IsOnMeshSurface() const { abort(); }
bool CTCPhysicsBase::IsOnGroundSurface() const { abort(); }
bool CTCPhysicsBase::CanCollideWithThings() const { abort(); }
bool CTCPhysicsBase::CanCollideWithThingsOneWay() const { abort(); }
bool CTCPhysicsBase::CanCollideWithLandscape() const { abort(); }
bool CTCPhysicsBase::CanInteractWithThings() const { abort(); }
bool CTCPhysicsBase::IsExcludingCreatures() const { abort(); }
bool CTCPhysicsBase::IsPhysicsMeshImpassable() const { abort(); }
float CTCPhysicsBase::GetFacingAngleXY() const { abort(); }
float CTCPhysicsBase::GetFacingAngleYZ() const { abort(); }
float CTCPhysicsBase::GetFacingAngleXZ() const { abort(); }
void CTCPhysicsBase::SetFacingAngleXY(float) { abort(); }
void CTCPhysicsBase::SetFacingAngleYZ(float) { abort(); }
void CTCPhysicsBase::SetFacingAngleXZ(float) { abort(); }
C3DVector CTCPhysicsBase::GetFacingVector() const { abort(); }
C3DVector CTCPhysicsBase::GetFacingVector(float) const { abort(); }
const CRightHandedSet & CTCPhysicsBase::GetRHSet() const { abort(); }
CRightHandedSet CTCPhysicsBase::GetRHSet(float) const { abort(); }
const CRightHandedSet & CTCPhysicsBase::GetLastRHSet() const { abort(); }
void CTCPhysicsBase::SetFacingAnglesFromRHSet(const CRightHandedSet &) { abort(); }
void CTCPhysicsBase::SetRHSet(const CRightHandedSet &) { abort(); }
C3DVector CTCPhysicsBase::GetImpulse() const { abort(); }
void CTCPhysicsBase::SetRHSetAsFlushOnNormal(const C3DVector &) { abort(); }
void CTCPhysicsBase::SetRHSetAsFlushOnGround() { abort(); }
float CTCPhysicsBase::GetRenderZOffset(float) const { abort(); }
void CTCPhysicsBase::ResetInterpolation() { abort(); }
void CTCPhysicsBase::ApplyControlledImpulse(const C3DVector &) { abort(); }
void CTCPhysicsBase::ApplyControlledAcceleration(const C3DVector &,float) { abort(); }
bool CTCPhysicsBase::IsPushableByHero() const { abort(); }
void CTCPhysicsBase::SetAsPushableByHero(bool) { abort(); }
void CTCPhysicsBase::FrameUpdate() { abort(); }
bool CTCPhysicsBase::HasFrameUpdate() const { abort(); }
void CTCPhysicsBase::SetPhysicsMeshBankIndex(long) { abort(); }
void CTCPhysicsBase::SetScaleFromOwner() { abort(); }
void CTCPhysicsBase::ConstructFromParams(const CTCParamsBase &) { abort(); }
void CTCPhysicsBase::OnCreate() { abort(); }
void CTCPhysicsBase::InitialActivate() { abort(); }
void CTCPhysicsBase::Move() { abort(); }
bool CTCPhysicsBase::DrawGetPhysicsDebugInfo(CThingPhysicalDebugInfo &) const { abort(); }
void CTCPhysicsBase::OnSerialise(CPersistContext &,bool) { abort(); }
bool CTCPhysicsBase::IsComponentSerialisable() const { abort(); }
bool CTCPhysicsBase::IsSerialisableForHeroState() const { abort(); }
bool CTCPhysicsBase::IsCopyable() const { abort(); }
void CTCPhysicsBase::FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo &) const { abort(); }
bool CTCPhysicsBase::HasCollidedWithThingFromTo(const CTCPhysicsBase &,const C3DVector &,const C3DVector &,CPhysicsCollideResponse &) const { abort(); }
bool CTCPhysicsBase::HasCollidedWithThingAt(const CTCPhysicsBase &,const C3DVector &,CPhysicsCollideResponse &) const { abort(); }
bool CTCPhysicsBase::HasCollidedWithLandscapeAt(const C3DVector &,CPhysicsCollideResponse &) const { abort(); }
const CThingPhysicsMeshInfo * CTCPhysicsBase::GetPhysicsMeshInfo() const { abort(); }
void CTCPhysicsBase::UpdateInterpolation() { abort(); }
void CTCPhysicsBase::UpdateOldRHSet() { abort(); }
void CTCPhysicsBase::UpdateOldPos() { abort(); }

int main() {
    FixtureWorld world; FixtureThingManager manager; SearchFixture tools(manager,world);
    FixtureThing thing, unrelated;
    FixturePhysics physics(thing); FixtureDriver driver(thing);
    CTCMapwho component(thing); NThingMap::CThingMap map1,map2;
    init_map(map1); init_map(map2);
    NThingMap::CMapwhoNode nodes[3];
    for(unsigned i=0;i<3;++i) {
        nodes[i].PMapwho=&component; nodes[i].PNext=0; nodes[i].PPrevious=0; nodes[i].PCell=0;
    }
    nodes[0].PNext=&nodes[1];
    map1.Cells[0][0].PFirstNode=&nodes[0];
    map1.Cells[0][3].PFirstNode=&nodes[2];
    map1.Cells[1][0].PFirstNode=&nodes[2];
    map2.Cells[0][0].PFirstNode=&nodes[2];
    maps[0]=&map1; maps[1]=&map2;
    observed=&thing;
    unsigned cases=0;
    for(unsigned geometry=0;geometry<9;++geometry) {
        for(unsigned mask=0;mask<512;++mask) {
            bool excluded=(mask&1)!=0, avoids=(mask&2)!=0, has_physics=(mask&4)!=0;
            interacts=(mask&8)!=0; collides=(mask&16)!=0;
            unsigned flags=((mask&32)?8:0)|((mask&64)?4:0);
            bool has_driver=(mask&128)!=0, orb=(mask&256)!=0;
            for(unsigned source=0;source<2;++source) {
                query.TLX=query.TLY=0; query.BRX=query.BRY=2;
                map_count=2; NThingMap::MaxLayers=2;
                if(geometry==0) map_count=0;
                if(geometry==1) NThingMap::MaxLayers=0;
                if(geometry==2) { query.BRX=0; NThingMap::MaxLayers=1; }
                if(geometry==3) { query.BRY=0; NThingMap::MaxLayers=1; }
                if(geometry==4) { query.TLX=1; query.BRX=0; NThingMap::MaxLayers=1; }
                if(geometry==5) { query.TLY=1; query.BRY=0; NThingMap::MaxLayers=1; }
                if(geometry==6) { query.TLX=1; query.BRY=1; NThingMap::MaxLayers=1; }
                if(geometry==7) { query.TLX=1; query.TLY=1; }
                bool visit=geometry>=7;
                unsigned long previous=tools.SearchID;
                component.SetSearchID(previous);
                evading=avoids?&thing:0; driver_kind=orb?TCI_EXPERIENCE_ORB:TCI_PHYSICS;
                thing.set(has_physics?&physics:0,has_driver?&driver:0,flags);
                CThingFilter_IsNot first(excluded?thing:unrelated);
                CThingFilter_ShotsToCheckForCollisionWith second;
                CThingFilter_SolidToThing third(source?thing:unrelated);
                ShotCollisionFilter filter(first,second,third);
                std::vector<CThing*> out;
                out.push_back(&unrelated);
                if(mask&8) { out.push_back(&thing); out.clear(); out.push_back(&unrelated); }
                DecisionTrace initial={0}; trace=initial;
                tools.NoThingsScanned=999; unsigned long previous_lookups=tools.NoLookups;
                map_calls=clip_calls=0;
                tools.GetAllThingsInRoughArea<CThing>(query,filter,out);
                bool eligible=visit && !excluded && !avoids && has_physics;
                bool physical=eligible && (interacts || collides);
                bool evaluate_driver=physical && flags==0 && has_driver;
                bool final_check=physical && (flags!=0 || (has_driver && orb));
                require(out.size()==1+(final_check && !source) && out[0]==&unrelated);
                if(out.size()==2) require(out[1]==&thing);
                require(trace.is_not==unsigned(visit) && trace.evade==unsigned(visit && !excluded));
                require(trace.interaction==unsigned(eligible) && trace.collision==unsigned(eligible && !interacts));
                require(trace.driver==unsigned(evaluate_driver) && trace.solid==unsigned(final_check));
                require(component.GetSearchID()==previous+(visit?1:0));
                require(tools.NoLookups==previous_lookups+1 && tools.SearchID==previous+1 && tools.NoThingsScanned==0);
                require(map_calls==1 && clip_calls==map_count && tools.maps_empty());
                ++cases;
            }
        }
    }
    require(cases==9216);
    // An unsigned search-stamp wrap skips both equal and newer existing stamps.
    query.TLX=query.TLY=0; query.BRX=query.BRY=2;
    map_count=2; NThingMap::MaxLayers=2;
    CThingFilter_IsNot no_exclusion(unrelated);
    CThingFilter_ShotsToCheckForCollisionWith shot_filter;
    CThingFilter_SolidToThing solid(unrelated);
    ShotCollisionFilter filter(no_exclusion,shot_filter,solid);
    std::vector<CThing*> out;
    tools.SearchID=~0UL; component.SetSearchID(0);
    tools.GetAllThingsInRoughArea<CThing>(query,filter,out);
    require(out.empty() && tools.SearchID==0 && component.GetSearchID()==0);
    component.SetSearchID(8);
    tools.GetAllThingsInRoughArea<CThing>(query,filter,out);
    require(out.empty() && tools.SearchID==1 && component.GetSearchID()==8);
    // Distinct objects retain their first encounter order across cell, layer and map.
    FixtureThing later; CTCMapwho later_component(later);
    thing.set(&physics,0,8); later.set(&physics,0,4);
    evading=0; interacts=true; collides=false;
    component.SetSearchID(0); later_component.SetSearchID(0);
    nodes[1].PMapwho=&later_component;
    tools.GetAllThingsInRoughArea<CThing>(query,filter,out);
    require(out.size()==2 && out[0]==&thing && out[1]==&later);
    require(component.GetSearchID()==2 && later_component.GetSearchID()==2 && tools.maps_empty());

    puts("007c2d10_TEST PASS");
    return 0;
}
