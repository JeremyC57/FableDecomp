#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_WEAPON_TRAIL_DRAW_PASS29
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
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
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCMeleeTrap.h"
#include "engine/CTCWeaponTrail.h"
#include "engine/CThingGameObject.h"
#include "engine/ThingAlive.h"
#include "engine/CThingSearchTools.h"
#include "engine/CWorld.h"
#include "engine/CThingFilter_IsNotList.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CFilter_Bind4.h"
#include "engine/C2DBoxI.h"
#include "fable_assert.h"

namespace {
// Ego_d and FableWin put these one-byte function objects in the trap translation unit.
class CThingFilter_IsAbleToBeAttacked {
public:
    bool operator()(const CThing&) const;
};
class CThingFilter_IsAffectedByTraps {
public:
    bool operator()(const CThing&) const;
};
class CGetThingFromIntelligentPointer {
public:
    const CThing* operator()(const std::pair<CIntelligentPointer<CThing>, long>& entry) const {
        return entry.first.Get();
    }
    const CThing* operator()(const CIntelligentPointer<CThing>& entry) const {
        return entry.Get();
    }
};
}
#define FABLE_RETAIL_STLP_TRANSFORM_PASS30
#include "stlport/fable_algorithm.h"
inline ETCInterfaceType __fastcall CTCWeaponTrail::StatGetInterfaceType() { return TCI_WEAPON_TRAIL; }
typedef std::vector<std::pair<C3DVector, C3DVector> > CPointPairVector;

// Fidelity: tc_trap.obj retains a frame pointer for the primary loop.
#pragma optimize("y", off)

#pragma comment(linker, "/alternatename:?GetAllThingsInRoughArea@CThingSearchTools@@QBEXABVC2DBoxI@@ABV?$CFilter_Bind4@VCThingFilter_IsNotList@@VCThingFilter_IsAbleToBeAttacked@?A0x7ff071bd@@V?$unary_negate@VCThingFilter_HasTC@@@std@@VCThingFilter_IsAffectedByTraps@3@@@AAV?$vector@PAVCThingGameObject@@V?$allocator@PAVCThingGameObject@@@std@@@std@@@Z=@NativeSearch@20")
#else
#include "0078891d.cpp"
#endif
typedef std::vector<CPointPairVector> Trails;
typedef std::pair<C3DVector, C3DVector> Pair;
typedef std::pair<CIntelligentPointer<CThing>, long> Hit;
typedef CFilter_Bind4<CThingFilter_IsNotList, CThingFilter_IsAbleToBeAttacked,
    std::unary_negate<CThingFilter_HasTC>, CThingFilter_IsAffectedByTraps> Filters;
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
extern "C" void __fastcall InvokeTrap(CTCMeleeTrap*, void*, float, float);
#pragma comment(linker, "/alternatename:@InvokeTrap@16=?PerformPossibleTrapDamage@CTCMeleeTrap@@AAEXMM@Z")
bool __fastcall GFAssertFailed(const char*,const char*,const char*,unsigned long) { abort(); }
static void check(bool okay) { if (!okay) ++errors; }
static unsigned id(const CThing* thing) {
    for (unsigned i=0; i<8; ++i) if (candidates[i].get()==thing) return i;
    ++errors; return 0;
}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    return pointerAt<CBaseObject>(const_cast<CBaseIntelligentPointer*>(this), 4);
}
template<> void std::vector<const CThing*>::push_back(const CThing* const& value) {
    Range<const CThing*>& b = range<const CThing*>(this);
    if (!b.first) { b.first = static_cast<const CThing**>(malloc(8*sizeof(*b.first))); b.last=b.first; b.limit=b.first+8; }
    check(b.last != b.limit); *b.last++=value;
}
bool CThingFilter_IsNotList::operator()(const CThing& thing) const {
    check(PNotList && !PNotList2);
    if (PNotList->size() != (hit?1u:0u)+(immune?1u:0u)) ++errors;
    if (hit) check((*PNotList)[0]==candidates[0].get());
    if (immune) check((*PNotList)[hit?1:0]==candidates[1].get());
    for (unsigned i=0; i<PNotList->size(); ++i) if ((*PNotList)[i]==&thing) return false;
    return true;
}
bool CThingFilter_IsAbleToBeAttacked::operator()(const CThing& thing) const { return id(&thing)!=2; }
bool CThingFilter_IsAffectedByTraps::operator()(const CThing& thing) const { return id(&thing)!=4; }
const C3DVector& CThing::GetPos() const { check(this==parent.get()); return position; }
CWorld& CTCBase::GetWorld() const { check(this==trap.get()); return *world.get(); }
template<> void FABLE_FASTCALL std::__destroy_aux(CPointPairVector* first, CPointPairVector* last, const std::__false_type&) {
    for (; first!=last; ++first) free(range<Pair>(first).first);
}
extern "C" void __fastcall NativeSearch(const CThingSearchTools* self, void*, const C2DBoxI& box, const Filters& filters, Results& result) {
    ++searched; check(self==search.get());
    const long x=long(position.X), y=long(position.Y), r=long(definition.get()->TriggerRadius);
    check(box.TLX==x-r && box.TLY==y-r && box.BRX==x+r && box.BRY==y+r);
    Range<CThingGameObject*>& b = range<CThingGameObject*>(&result); check(!b.first);
    if (candidatesCount) {
        b.first=static_cast<CThingGameObject**>(malloc(sizeof(*b.first)*candidatesCount));
        b.last=b.first; b.limit=b.first+candidatesCount;
        for (unsigned i=0; i<candidatesCount; ++i) if (filters(*candidates[i].get())) *b.last++=candidates[i].get();
    }
}
template<class T, class Container, class Filter>
void CThingSearchTools::GetAllThingsInRoughArea(const C2DBoxI& box,const Filter& filters,Container& results) const {
    NativeSearch(this,0,box,filters,results);
}
void CTCWeaponTrail::GetAllTrailsLastWeaponTrailPoints(Trails& trails) const {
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
void CTCMeleeTrap::ProcessPossibleStrike(float ar,float dm,const Pair& prev,const Pair& curr,CThing& target) {
    check(this==trap.get() && ar==radius && dm==damage && strikes<64);
    check(prev.first.X==prev.second.Y && curr.first.X==curr.second.Y);
    targetIndex[strikes]=id(&target); previousPoint[strikes]=unsigned(prev.first.X); currentPoint[strikes++]=unsigned(curr.first.X);
}
int __cdecl main() {
    typedef std::pair<ETCInterfaceType,CTCBase*> Component;
    Component component(TCI_WEAPON_TRAIL,weapon.get());
    Range<Component>& map=range<Component>(parent.data+0x44); map.first=&component; map.last=map.limit=&component+1;
    pointerAt<CThing>(trap.data,4)=parent.get(); pointerAt<CTrapDef>(trap.data,0x54)=definition.get();
    pointerAt<CThingSearchTools>(world.data,0x20)=search.get();
    *reinterpret_cast<unsigned long*>(candidates[3].data+0x20+(0x77/32)*4)=1ul<<(0x77%32);
    unsigned long hitWords[sizeof(Hit)/4], immuneWords[sizeof(CIntelligentPointer<CThing>)/4];
    pointerAt<CThing>(hitWords,4)=candidates[0].get(); pointerAt<CThing>(immuneWords,4)=candidates[1].get();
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
            InvokeTrap(trap.get(),0,radius,damage);
            check(trailsRequested==(active?1u:0u) && searched==(active?1u:0u));
            unsigned expected=0;
            if (active) for (unsigned i=0;i<candidatesCount;++i) {
                if ((i==0 && hit) || (i==1 && immune) || i==2 || i==3 || i==4) continue;
                for (unsigned j=0;j<ntrails;++j) for (unsigned k=1;k<counts[j];++k) {
                    check(targetIndex[expected]==i && previousPoint[expected]==j*10+k-1 && currentPoint[expected]==j*10+k);
                    ++expected;
                }
            }
            check(expected==strikes);
        }
    printf("0078891d_TEST %s\n%u cases\n",errors?"FAIL":"PASS",cases); return errors!=0;
}
