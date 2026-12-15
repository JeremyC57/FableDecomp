#ifdef FABLE_TEST_WITH_TRAP_STRIKE
#define FABLE_TEST_WITH_TRAP_TRAILS
#endif
#ifdef FABLE_TEST_WITH_TRAP_TRAILS
#define FABLE_TEST_WITH_TRAP_SPATIAL
#endif
#ifdef FABLE_TEST_WITH_TRAP_SPATIAL
#define FABLE_TEST_WITH_TRAP_COMBAT
#endif
#ifdef FABLE_TEST_WITH_TRAP_COMBAT
#define FABLE_TEST_WITH_TRAP_OWNERS
#endif
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_TEST_TRAP_ACCESS
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_WEAPON_TRAIL_DRAW_PASS29

#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CONTEXTSENSITIVEITEM_QUERY_PASS28
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE

#define FABLE_RETAIL_MELEE_TRAP_PERFORM_PASS32
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CTCMELEETRAP_VSLOTS3
#define FABLE_RETAIL_MELEE_STRIKE_DAMAGE_PASS31
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_STATTYPEFLAGS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_THINGFILTER_ISNOTLIST_INLINE_CTOR
#define FABLE_RETAIL_IS_THING_ALIVE

#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCMeleeTrap.h"
#include "engine/CTCWeaponTrail.h"
#include "engine/CThingGameObject.h"
#include "engine/ThingAlive.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CTCMapwho.h"
#include "engine/CThingSearchTools.h"
#include "engine/CWorld.h"
#include "engine/CThingFilter_IsNotList.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CFilter_Bind4.h"
#include "engine/C2DBoxI.h"
#include "fable_assert.h"
#define FABLE_RETAIL_WHISPER_POTION_COMBAT_PASS29
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#include "engine/NCreatureMode.h"
#include "engine/CTCCreatureModeManager.h"

typedef std::vector<std::pair<C3DVector, C3DVector> > CPointPairVector;


struct CMeleeTrapTest {
    static CWorld& world(CTCMeleeTrap& trap){return trap.GetWorld();}
    static void strike(CTCMeleeTrap& trap, float radius,float damage,const std::pair<C3DVector,C3DVector>& segment,CThing& target){
        trap.ProcessPossibleStrike(radius,damage,segment,segment,target);
    }
    static void perform(CTCMeleeTrap& trap, float radius, float damage) {
        trap.PerformPossibleTrapDamage(radius, damage);
    }
};
typedef std::vector<CPointPairVector> Trails;
typedef std::pair<C3DVector, C3DVector> Pair;
typedef std::pair<CIntelligentPointer<CThing>, long> Hit;
typedef std::vector<CThingGameObject*> Results;
template<class T> union FixtureStorage {
    unsigned long align;
    unsigned char data[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(data); }
};
template<class T> struct Range { T* first; T* last; T* limit; };
template<class T> static Range<T>& range(void* data) { return *reinterpret_cast<Range<T>*>(data); }
template<class T> static T*& pointerAt(void* ptr, unsigned offset) {
    return *reinterpret_cast<T**>(static_cast<char*>(ptr) + offset);
}
static FixtureStorage<CThing> parent;
static FixtureStorage<CThingGameObject> candidates[8];
static FixtureStorage<CTCMeleeTrap> trap;
static FixtureStorage<CTCWeaponTrail> weapon;
static FixtureStorage<CWorld> world;
static FixtureStorage<CThingSearchTools> search;
static FixtureStorage<CTrapDef> definition;
static C3DVector position(0, 0, 0);
static unsigned errors, searched, trailsRequested, strikes, cases;
static unsigned counts[3], ntrails, candidatesCount;
static bool hit, immune;
static float radius, damage;
static unsigned targetIndex[64], previousPoint[64], currentPoint[64];
bool __fastcall GFAssertFailed(const char*,const char*,const char*,unsigned long) { abort(); }
static void check(bool okay) { if (!okay) ++errors; }
static unsigned id(const CThing* thing) {
    for (unsigned i=0; i<8; ++i) if (candidates[i].get()==thing) return i;
    ++errors; return 0;
}
#ifndef FABLE_TEST_WITH_TRAP_SPATIAL
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    return pointerAt<CBaseObject>(const_cast<CBaseIntelligentPointer*>(this), 4);
}
#endif
#ifndef FABLE_TEST_WITH_TRAP_TRAILS
inline bool CThingFilter_IsNotList::operator()(const CThing& thing) const {
    check(PNotList && !PNotList2);
    if (PNotList->size() != (hit?1u:0u)+(immune?1u:0u)) ++errors;
    if (hit) check((*PNotList)[0]==candidates[0].get());
    if (immune) check((*PNotList)[hit?1:0]==candidates[1].get());
    for (unsigned i=0; i<PNotList->size(); ++i) if ((*PNotList)[i]==&thing) return false;
    return true;
}
#endif
#ifndef FABLE_TEST_WITH_TRAP_SPATIAL
inline const C3DVector& CThing::GetPos() const { check(this==parent.get()); return position; }
inline CWorld& CTCBase::GetWorld() const { check(this==trap.get()); return *world.get(); }
#endif
#ifndef FABLE_TEST_WITH_TRAP_TRAILS
template<> inline void FABLE_FASTCALL std::__destroy_aux(CPointPairVector* first, CPointPairVector* last, const std::__false_type&) {
    for (; first!=last; ++first) free(range<Pair>(first).first);
}
#endif
static FixtureStorage<NThingMap::CThingMap> fixtureMap;
static FixtureStorage<CTCMapwho> mapComponents[8];
static NThingMap::CMapwhoNode nodes[8];
static NThingMap::CMapwhoLevelInfo level;
static NThingMap::CThingMapCell cell;
static Range<NThingMap::CThingMapCell> cellRow;
static FixtureStorage<CTCCreatureModeManager> modeManager;
static unsigned filterChecks, clipped, modeCalls;
class TestMode {
public:
    virtual ~TestMode(){}
    virtual NCreatureMode::EMode GetType() const {++modeCalls;return NCreatureMode::MODE_HIT_BY_EPIC_SPELL;}
};
static TestMode epic;
#ifdef FABLE_TEST_WITH_TRAP_COMBAT
class KnockedMode {
public:
    virtual ~KnockedMode(){}
    virtual NCreatureMode::EMode GetType() const {++modeCalls;return static_cast<NCreatureMode::EMode>(0x1d);}
};
static KnockedMode knockedMode;
static FixtureStorage<CTCCreatureModeManager> knockedManager;
#endif
unsigned long CThingSearchTools::NoLookups, CThingSearchTools::NoThingsScanned, CThingSearchTools::SearchID;
namespace NThingMap {
    long MaxLayers=1;
    extern const CLayerInfo LayerInfo[1]={};
}
#ifndef FABLE_TEST_WITH_TRAP_COMBAT
inline bool __fastcall NCreatureMode::IsAbleToBeAttacked(const CThing& thing){++filterChecks;return id(&thing)!=2;}
#endif
#ifndef FABLE_TEST_WITH_TRAP_SPATIAL
inline void CThingSearchTools::GetAllThingMapsInArea(const C2DBoxI& box, std::vector<NThingMap::CThingMap*>& maps) const {
    ++searched;check(this==search.get());
    const long x=long(position.X),y=long(position.Y),r=long(definition.get()->TriggerRadius);
    check(box.TLX==x-r && box.TLY==y-r && box.BRX==x+r && box.BRY==y+r);
    static NThingMap::CThingMap* entry=fixtureMap.get();
    Range<NThingMap::CThingMap*>& pointers=range<NThingMap::CThingMap*>(&maps);
    check(pointers.first==pointers.last);
    pointers.first=&entry;pointers.last=pointers.limit=&entry+1;
}
inline C2DBoxI CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap& map,const C2DBoxI& area)const {
    ++clipped;check(this==search.get() && &map==fixtureMap.get());
    C2DBoxI result;result.TLX=result.TLY=0;result.BRX=result.BRY=1;return result;
}
#endif
#ifndef FABLE_TEST_WITH_TRAP_OWNERS
inline bool CThingFilter_HasTC::operator()(const CThing& thing) const {return thing.HasTC(Type);}
inline CTCCreatureModeManager::CModeBase& CTCCreatureModeManager::GetCurrentMode() const {
    check(this==modeManager.get());return *reinterpret_cast<CModeBase*>(&epic);
}
namespace std {
inline void* __fastcall __copy_trivial(const void* first,const void* last,void* dest) {
    const unsigned bytes=static_cast<const char*>(last)-static_cast<const char*>(first);
    return static_cast<char*>(memmove(dest,first,bytes))+bytes;
}
}
static void checkFixtureBodies(){
    char bytes[3]={'a','b','c'};
    check(std::__copy_trivial(bytes,bytes+2,bytes+1)==bytes+3 && bytes[2]=='b');
    CThingFilter_HasTC filter(TCI_SHOT_DEFINITION);check(!filter(*candidates[0].get()));
    check(modeManager.get()->GetCurrentMode().GetType()==NCreatureMode::MODE_HIT_BY_EPIC_SPELL);
    modeCalls=0;
}
#endif
#ifdef FABLE_TEST_WITH_TRAP_SPATIAL
extern "C" void registerTrapWorld(CWorld*);
struct MapInfo {NThingMap::CThingMap* map;long references;};
static MapInfo activeMaps[2];
static MapInfo* mapPointers[2];
static unsigned long mapManagerWords[16];
static FixtureStorage<NThingMap::CThingMap> distantMap;
static unsigned char physics[sizeof(C3DVector)+12];
struct SmartRecord {CThing* observed;unsigned long refs;};
static SmartRecord hitControl,immuneControl;
static void updateSpatialFixture(){
    registerTrapWorld(world.get());
    pointerAt<void>(parent.data,0x60)=physics;
    *reinterpret_cast<C3DVector*>(physics+12)=position;
    pointerAt<void>(search.data,4)=mapManagerWords;
    activeMaps[0].map=distantMap.get();activeMaps[1].map=fixtureMap.get();
    for(unsigned i=0;i<2;++i){activeMaps[i].references=1;mapPointers[i]=activeMaps+i;}
    Range<MapInfo*>& active=range<MapInfo*>(reinterpret_cast<char*>(mapManagerWords)+0x14);
    active.first=mapPointers;active.last=active.limit=mapPointers+2;
    C2DBoxI& area=fixtureMap.get()->Area;area.TLX=static_cast<long>(position.X);area.TLY=static_cast<long>(position.Y);area.BRX=area.TLX+1;area.BRY=area.TLY+1;
    C2DBoxI& other=distantMap.get()->Area;other.TLX=other.TLY=10000;other.BRX=other.BRY=10001;
}
#endif
static void prepareMap(bool includeLast){
    typedef std::pair<ETCInterfaceType,CTCBase*> Component;
#ifdef FABLE_TEST_WITH_TRAP_COMBAT
    static Component knockedComponent(TCI_ENTITY_MODE_MANAGER,knockedManager.get());
    static void* knockedHead[2];static void* knockedNode[5];
    knockedHead[0]=knockedNode;pointerAt<void>(knockedManager.data,12)=knockedHead;knockedNode[2]=&knockedMode;
    Range<Component>& knockedTable=range<Component>(candidates[2].data+0x44);
    knockedTable.first=&knockedComponent;knockedTable.last=knockedTable.limit=&knockedComponent+1;
    *reinterpret_cast<unsigned long*>(candidates[2].data+0x20+(TCI_ENTITY_MODE_MANAGER/32)*4)|=1ul<<(TCI_ENTITY_MODE_MANAGER%32);
#endif
    static Component modeComponent(TCI_ENTITY_MODE_MANAGER,modeManager.get());
    static void* sentinel[2];static void* node[5];
    sentinel[0]=node;pointerAt<void>(modeManager.data,12)=sentinel;node[2]=&epic;
    Range<Component>& table=range<Component>(candidates[4].data+0x44);
    table.first=&modeComponent;table.last=table.limit=&modeComponent+1;
    *reinterpret_cast<unsigned long*>(candidates[4].data+0x20+(TCI_ENTITY_MODE_MANAGER/32)*4)|=1ul<<(TCI_ENTITY_MODE_MANAGER%32);
    level.Extents.X=1;level.Extents.Y=1;
    Range<NThingMap::CMapwhoLevelInfo>& levels=range<NThingMap::CMapwhoLevelInfo>(fixtureMap.data+4);
    levels.first=&level;levels.last=levels.limit=&level+1;
    Range<Range<NThingMap::CThingMapCell> >& rows=range<Range<NThingMap::CThingMapCell> >(fixtureMap.data+0x14);
    rows.first=&cellRow;rows.last=rows.limit=&cellRow+1;
    cellRow.first=&cell;cellRow.last=cellRow.limit=&cell+1;cell.PFirstNode=candidatesCount?&nodes[0]:0;
    for(unsigned i=0;i<candidatesCount;++i){
        nodes[i].PMapwho=mapComponents[i].get();nodes[i].PNext=i+1<candidatesCount?nodes+i+1:0;
        pointerAt<CThing>(mapComponents[i].data,4)=candidates[i].get();
        *reinterpret_cast<unsigned long*>(candidates[i].data+0x6c)=(i==7 && !includeLast)?3:7;
    }
}
#ifndef FABLE_TEST_WITH_TRAP_TRAILS
inline void CTCWeaponTrail::GetAllTrailsLastWeaponTrailPoints(Trails& trails) const {
    ++trailsRequested; check(this==weapon.get()); Range<CPointPairVector>& lists=range<CPointPairVector>(&trails);
    if (!ntrails) return;
    lists.first=static_cast<CPointPairVector*>(malloc(sizeof(CPointPairVector)*ntrails)); lists.last=lists.first+ntrails; lists.limit=lists.last;
    for (unsigned i=0; i<ntrails; ++i) {
        new (lists.first+i) CPointPairVector;
        Range<Pair>& points=range<Pair>(lists.first+i);
        if (counts[i]) {
            points.first=static_cast<Pair*>(malloc(sizeof(Pair)*counts[i]));
            points.last=points.first+counts[i]; points.limit=points.last;
            for (unsigned j=0; j<counts[i]; ++j) {
                const float value=float(i*10+j);
                new (points.first+j) Pair(C3DVector(value,2,3), C3DVector(4,value,6));
            }
        }
    }
}
#else
long g_WeaponTrailInterpolationSteps=8;
struct TrailNode {TrailNode* next;TrailNode* previous;C3DVector top,bottom;float creationTime;};
static TrailNode heads[3],trailNodes[3][4];
static TrailNode* listHandles[3];
static void prepareWeaponTrails(){
    *reinterpret_cast<long*>(weapon.data+0x0c)=ntrails;
    Range<TrailNode*>& list=range<TrailNode*>(weapon.data+0x48);
    list.first=listHandles;list.last=list.limit=listHandles+ntrails;
    for(unsigned i=0;i<ntrails;++i){
        TrailNode* head=&heads[i];listHandles[i]=head;
        head->next=counts[i]?trailNodes[i]:head;head->previous=counts[i]?trailNodes[i]+counts[i]-1:head;
        for(unsigned j=0;j<counts[i];++j){
            TrailNode& node=trailNodes[i][j];node.next=j+1<counts[i]?trailNodes[i]+j+1:head;node.previous=j?trailNodes[i]+j-1:head;
            node.top=C3DVector(float(i*10+j),2,3);node.bottom=C3DVector(4,float(i*10+j),6);
        }
    }
}
#endif
#ifndef FABLE_TEST_WITH_TRAP_STRIKE
inline void CTCMeleeTrap::ProcessPossibleStrike(float ar,float dm,const Pair& prev,const Pair& curr,CThing& target) {
    check(this==trap.get() && ar==radius && dm==damage && strikes<64);
    check(prev.first.X==prev.second.Y && curr.first.X==curr.second.Y);
    targetIndex[strikes]=id(&target); previousPoint[strikes]=unsigned(prev.first.X); currentPoint[strikes++]=unsigned(curr.first.X);
}
#else
namespace NHitLocations{class CHitLocation;}
class CTCHitLocations{
public: NHitLocations::CHitLocation* GetPCombatFirstHitLocationIntersectionWithTriangle(
    const std::vector<C3DVector>&,C3DVector&,C3DVector&,float);
};
static CTCHitLocations hitLocations[8];
static unsigned triangleQueries;
NHitLocations::CHitLocation* CTCHitLocations::GetPCombatFirstHitLocationIntersectionWithTriangle(
    const std::vector<C3DVector>& vertices,C3DVector&,C3DVector&,float tolerance){
    check(vertices.size()==3 && tolerance==0.25f && strikes<64);
    const C3DVector& current=vertices[0];const C3DVector& bottom=vertices[1];const C3DVector& previous=vertices[2];
    check(current.X==bottom.Y && current.Y==2 && current.Z==3 && bottom.X==4 && bottom.Z==6);
    check(previous.Y==2 && previous.Z==3);
    targetIndex[strikes]=unsigned(this-hitLocations);previousPoint[strikes]=unsigned(previous.X);
    currentPoint[strikes++]=unsigned(current.X);++triangleQueries;
    return 0;
}
static void giveStrikeTargetsHitLocations(){
    typedef std::pair<ETCInterfaceType,CTCBase*> Component;
    static Component entries[8];
    for(unsigned i=0;i<8;++i){
        if(i==2 || i==3 || i==4) continue;
        entries[i].first=TCI_HIT_LOCATIONS;entries[i].second=reinterpret_cast<CTCBase*>(hitLocations+i);
        Range<Component>& table=range<Component>(candidates[i].data+0x44);
        table.first=entries+i;table.last=table.limit=entries+i+1;
        *reinterpret_cast<unsigned long*>(candidates[i].data+0x20+(TCI_HIT_LOCATIONS/32)*4)|=1ul<<(TCI_HIT_LOCATIONS%32);
    }
}
#endif
#ifndef FABLE_TEST_WITH_TRAP_SPATIAL
struct FixtureSearchAccess: CThingSearchTools {
    void checkBounds(const C2DBoxI& box,std::vector<NThingMap::CThingMap*>& maps,const NThingMap::CThingMap& map) const{
        GetAllThingMapsInArea(box,maps);C2DBoxI clipped=ClipAndConvertWorldMapAreaToLocalArea(map,box);check(clipped.BRX==1);
    }
};
#endif
static void touchSubjectServices(){
#ifndef FABLE_TEST_WITH_TRAP_SPATIAL
    check(&parent.get()->GetPos()==&position);
    check(&CMeleeTrapTest::world(*trap.get())==world.get());
    unsigned long words[2]={0,0};pointerAt<CThing>(words,4)=candidates[0].get();
    check(reinterpret_cast<CBaseIntelligentPointer*>(words)->GetPItem()==candidates[0].get());
    Range<NThingMap::CThingMap*> storage={0,0,0};
    C2DBoxI box;box.TLX=box.TLY=box.BRX=box.BRY=0;
    reinterpret_cast<FixtureSearchAccess*>(search.get())->checkBounds(box,*reinterpret_cast<std::vector<NThingMap::CThingMap*>*>(&storage),*fixtureMap.get());
    searched=clipped=0;
#endif
    std::vector<const CThing*> none;CThingFilter_IsNotList excluded(none);check(excluded(*candidates[0].get()));
#ifndef FABLE_TEST_WITH_TRAP_TRAILS
    CPointPairVector* noneToDestroy=0;std::__destroy_aux(noneToDestroy,noneToDestroy,std::__false_type());
    Trails spans;weapon.get()->GetAllTrailsLastWeaponTrailPoints(spans);check(spans.empty());trailsRequested=0;
#endif
#ifndef FABLE_TEST_WITH_TRAP_STRIKE
    Pair segment(C3DVector(0,2,3),C3DVector(4,0,6));CMeleeTrapTest::strike(*trap.get(),radius,damage,segment,*candidates[0].get());strikes=0;
#endif
}
int __cdecl main() {
    touchSubjectServices();
#ifdef FABLE_TEST_WITH_TRAP_STRIKE
    giveStrikeTargetsHitLocations();
#endif
#ifndef FABLE_TEST_WITH_TRAP_OWNERS
    checkFixtureBodies();
#endif
    typedef std::pair<ETCInterfaceType,CTCBase*> Component;
#ifndef FABLE_TEST_WITH_TRAP_COMBAT
    check(NCreatureMode::IsAbleToBeAttacked(*candidates[0].get()));filterChecks=0;
#endif
    Component component(TCI_WEAPON_TRAIL,weapon.get());
    Range<Component>& map=range<Component>(parent.data+0x44); map.first=&component; map.last=map.limit=&component+1;
    pointerAt<CThing>(trap.data,4)=parent.get(); pointerAt<CTrapDef>(trap.data,0x54)=definition.get();
    pointerAt<CThingSearchTools>(world.data,0x20)=search.get();
    *reinterpret_cast<unsigned long*>(candidates[3].data+0x20+(0x77/32)*4)=1ul<<(0x77%32);
    unsigned long hitWords[sizeof(Hit)/4], immuneWords[sizeof(CIntelligentPointer<CThing>)/4];
    pointerAt<CThing>(hitWords,4)=candidates[0].get(); pointerAt<CThing>(immuneWords,4)=candidates[1].get();
#ifdef FABLE_TEST_WITH_TRAP_SPATIAL
    hitControl.observed=candidates[0].get();immuneControl.observed=candidates[1].get();
    hitControl.refs=immuneControl.refs=1;
    pointerAt<SmartRecord>(hitWords,4)=&hitControl;pointerAt<SmartRecord>(immuneWords,4)=&immuneControl;
#endif
    for (unsigned flags=0; flags<8; ++flags) for (ntrails=0; ntrails<=3; ++ntrails)
        for (candidatesCount=0;candidatesCount<=8;++candidatesCount) for (unsigned shift=0; shift<4; ++shift) {
            ++cases; searched=trailsRequested=strikes=0;
            const bool active=(flags&1)!=0; hit=(flags&2)!=0; immune=(flags&4)!=0;
            *reinterpret_cast<unsigned long*>(parent.data+0x20+(0x4c/32)*4)=active?(1ul<<(0x4c%32)):0;
            Range<Hit>& h=range<Hit>(trap.data+0x0c);h.first=reinterpret_cast<Hit*>(hitWords);h.last=h.limit=h.first+(hit?1:0);
            Range<CIntelligentPointer<CThing> >& im=range<CIntelligentPointer<CThing> >(trap.data+0x18);
            im.first=reinterpret_cast<CIntelligentPointer<CThing>*>(immuneWords);im.last=im.limit=im.first+(immune?1:0);
            for (unsigned k=0;k<3;++k)counts[k]=(shift+k)%4;
            position.X=shift%2 ? -13.75f : 19.5f; position.Y=shift%2 ? 28.75f : -17.25f;
            definition.get()->TriggerRadius=3.75f+shift; radius=0.25f+shift; damage=41.5f+flags;
#ifdef FABLE_TEST_WITH_TRAP_SPATIAL
            updateSpatialFixture();const unsigned lookupsBefore=CThingSearchTools::NoLookups;
#endif
#ifdef FABLE_TEST_WITH_TRAP_TRAILS
            prepareWeaponTrails();
#endif
            prepareMap((shift&1)!=0);
            CMeleeTrapTest::perform(*trap.get(),radius,damage);
#ifdef FABLE_TEST_WITH_TRAP_SPATIAL
            searched=CThingSearchTools::NoLookups-lookupsBefore;clipped+=searched;
            check(hitControl.refs==1 && immuneControl.refs==1);
#endif
#ifndef FABLE_TEST_WITH_TRAP_TRAILS
            check(trailsRequested==(active?1u:0u));
#endif
            check(searched==(active?1u:0u));
            unsigned expected=0;
            if (active) for (unsigned i=0;i<candidatesCount;++i) {
                if ((i==0 && hit) || (i==1 && immune) || i==2 || i==3 || i==4 || (i==7 && !(shift&1))) continue;
                for (unsigned j=0;j<ntrails;++j) for (unsigned k=1;k<counts[j];++k) {
                    check(targetIndex[expected]==i && previousPoint[expected]==j*10+k-1 && currentPoint[expected]==j*10+k);
                    ++expected;
                }
            }
            check(expected==strikes);
        }
#ifdef FABLE_TEST_WITH_TRAP_COMBAT
    check(CThingSearchTools::NoLookups==576 && clipped==576 && modeCalls==1408);
#else
    check(CThingSearchTools::NoLookups==576 && clipped==576 && modeCalls==256 && filterChecks==1792);
#endif
#ifdef FABLE_TEST_WITH_TRAP_STRIKE
    check(triangleQueries>100);printf("%u native strike triangles\n",triangleQueries);
#endif
    printf("%u native map scans, %u fixture attackability checks, %u mode queries\n",clipped,filterChecks,modeCalls);
    printf("0078891d_TEST %s\n%u cases\n",errors?"FAIL":"PASS",cases); return errors!=0;
}
