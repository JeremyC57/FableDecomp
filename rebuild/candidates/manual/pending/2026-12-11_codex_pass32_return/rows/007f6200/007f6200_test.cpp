#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISINMELEEASATTACKED
#define FABLE_TEST_MAIN_OBJECT
#define FABLE_RETAIL_SINGLETON_SET
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CTHINGFILTER_ENEMYCREATURE_CTOR
#define FABLE_RETAIL_THINGFILTER_ISNOTLIST_INLINE_CTOR
 #if !defined(FABLE_TEST_LINK_SUBJECT) || defined(FABLE_TEST_MAIN_OBJECT)
#define FABLE_RETAIL_TARGETINGAI_FILTER_CTOR_PASS32
#define FABLE_RETAIL_TARGETINGAI_FILTER_PREDICATE_PASS32
#endif
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_MANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
 #if !defined(FABLE_TEST_LINK_SUBJECT) || defined(FABLE_TEST_MAIN_OBJECT)
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
#else
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF_DECL
#endif
#define FABLE_RETAIL_IS_THING_ALIVE
#include "fable_string.h"
#include "engine/CTargetingDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCTargetingAI.h"
#include "engine/CTCTurncoat.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CTCEnemy.h"
#include "engine/NCreatureMode.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerGui.h"
#include "engine/ThingAlive.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_In2DRange.h"
#include "engine/CTCTargetingAI_Filters.h"
#include "engine/CThingCompare_BestCreatureToAttack.h"
#include "engine/CFilter_Bind2.h"
#ifdef _MSC_VER
#pragma intrinsic(sqrt)
#endif

#include "engine/CDefinitionManager.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static unsigned long characters[5][96], defs[5][80], baseDefs[5][32];
static unsigned long indexByCharacter[5], managerToken;
static unsigned passes[5], graphIndex, queried;
static bool inRange[5];
static std::vector<const CThing*> exclusions;
struct Node { Node* next; Node* previous; CClass* thing; };
static Node head, nodes[5];
static Node* listHeader = &head;
static CThingAICreature* actor(unsigned i) { return reinterpret_cast<CThingAICreature*>(characters[i]); }
static unsigned indexOf(const void* p) {
    for (unsigned i=0; i<5; ++i) if (p == characters[i]) return i;
    assert(false);
    return 0;
}

// Only the indexed creature-definition virtual and the four-byte string payload are
// used by the real GetSubDef<CCreatureDef> function. Refcounts begin with an outside owner.
CCharString::CCharString(const char* s, long n) {
    assert(!strcmp(s,"CCreatureDef") && n == -1);
    PStringData = reinterpret_cast<CCharStringData*>(const_cast<char*>(s));
}
CCharString::~CCharString() {}
class BaseDefFixture {
public:
    const void* Lookup(const CCharString&) const {
        for (unsigned i=0; i<5; ++i) if (this == reinterpret_cast<const BaseDefFixture*>(baseDefs[i])) {
            ++queried;
            return &indexByCharacter[i];
        }
        assert(false);
        return 0;
    }
};
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    assert(this == reinterpret_cast<CDefinitionManager*>(&managerToken) && index >= 100 && index < 105);
    unsigned i = index - 100;
    void* address = defs[i];
    ++defs[i][1];
    CDefPointer<CDefClassBase> handle;
    memcpy(&handle,&address,sizeof(address));
    return handle;
}
namespace NCreatureAI {
bool __fastcall IsAwareOfThingMoreGenerous(const CThingAICreature* from, const CThing* thing, bool flag) {
    assert(from == actor(0) && !flag);
    return (passes[indexOf(thing)] & 1) != 0;
}
}
bool CThingFilter_EnemyCreature::operator()(const CThing& thing) const {
    assert(&SourceThing == actor(0));
    return (passes[indexOf(&thing)] & 2) != 0;
}
bool CThingFilter_IsAICreatureWillingToAttack::operator()(const CThingCreatureBase& thing) const {
    assert(&SourceCreature == actor(0));
    return (passes[indexOf(&thing)] & 4) != 0;
}
bool CThingFilter_IsNot::operator()(const CThing& thing) const {
    assert(&Thing == actor(0));
    return &thing != actor(0) && (passes[indexOf(&thing)] & 8) != 0;
}
bool CThingFilter_IsNotList::operator()(const CThing& thing) const {
    assert(PNotList && !PNotList2);
    for (unsigned i=0; i<PNotList->size(); ++i) if ((*PNotList)[i] == &thing) return false;
    return (passes[indexOf(&thing)] & 16) != 0;
}
bool CThingFilter_IsThingAbleToBeEngagedInCombat::operator()(const CThing& thing) const {
    return (passes[indexOf(&thing)] & 32) != 0;
}
bool CThingFilter_In2DRange::operator()(const CThing& thing) const {
    assert(Range == 9 && Pos.X == 3 && Pos.Y == 4);
    return inRange[indexOf(&thing)];
}
const std::list<CClass*>& CThingSearchTools::PeekTypeList(long id) const {
    assert(id == 1);
    return *reinterpret_cast<const std::list<CClass*>*>(&listHeader);
}
static void setGhost(unsigned i, bool ghost) { reinterpret_cast<unsigned char*>(defs[i])[0xe4] = ghost; }
static void setState(unsigned i, unsigned state) { reinterpret_cast<unsigned char*>(characters[i])[0x91] = static_cast<unsigned char>(state); }
static void setup() {
    static void* slots[15];
    const void* (BaseDefFixture::*lookup)(const CCharString&) const = &BaseDefFixture::Lookup;
    assert(sizeof(lookup) == sizeof(slots[14]));
    memcpy(&slots[14],&lookup,sizeof(lookup));
    head.next = nodes;
    head.previous = nodes+4;
    for (unsigned i=0; i<5; ++i) {
        indexByCharacter[i] = i+100;
        baseDefs[i][0] = reinterpret_cast<unsigned long>(slots);
        baseDefs[i][1] = defs[i][1] = 1;
        baseDefs[i][0x1c/4] = reinterpret_cast<unsigned long>(&managerToken);
        characters[i][0x70/4] = reinterpret_cast<unsigned long>(baseDefs[i]);
        setState(i,12);
        nodes[i].next = i==4 ? &head : nodes+i+1;
        nodes[i].previous = i==0 ? &head : nodes+i-1;
        nodes[i].thing = reinterpret_cast<CClass*>(characters[i]);
        passes[i] = 63;
        inRange[i] = true;
    }
}
static void checkCounts() {
    for (unsigned i=0; i<5; ++i) assert(baseDefs[i][1] == 1 && defs[i][1] == 1);
}

static unsigned long controller[20], perceptionData[40], turncoatData[8], gameData[16], managerData[8],
                     playerData[128], mapData[4], worldData[4], searchData[4], guiData[4], weights[40];
static const C3DVector parentPos(3,4,5), controlledPos(12,4,5), candidatePos(12,4,-4);
class PlayerFlag {
public:
    bool Read() const { return (characters[indexOf(this)][0x6c/4] & 32) != 0; }
};
bool CThingCreatureBase::IsInMeleeAsAttacked() const { return false; }
static bool inMap, incapacitated, turncoated, enemies;
static int frame, markerUpdates, mapSearches;
static CThing* perceived;
static CThingAICreature* activeSubject = actor(0);
static std::pair<ETCInterfaceType,CTCBase*> components[2];
static unsigned long emptyList[2], excludedNode[4];
static void storePtr(unsigned long& field, const void* p) { field = reinterpret_cast<unsigned long>(p); }

CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) { PData = reinterpret_cast<CBaseObjectPointer*>(p); }

CMainGameComponent* CMainGameComponent::PMainGameComponent = reinterpret_cast<CMainGameComponent*>(gameData);
long CMainGameComponent::ConstantFPS = 4;
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass = CCountedPointer<CPlayerGui>();
template<> void CCountedPointer<CPlayerGui>::Reset(CPlayerGui* data) { Data = data; Info = 0; }
void CPlayerGui::UpdateMiniMapMarkers(bool full) { assert(!full && this == reinterpret_cast<CPlayerGui*>(guiData)); ++markerUpdates; }

const C3DVector& CThing::GetPos() const {
    if (this == actor(0)) return parentPos;
    if (this == actor(3)) return candidatePos;
    assert(this == actor(4));
    return controlledPos;
}
bool __fastcall NCreatureMode::IsIncapacitated(const CThing& t) { assert(&t==actor(1)); return incapacitated; }
bool CTCTurncoat::IsTurncoated() const { assert(this == reinterpret_cast<CTCTurncoat*>(turncoatData)); return turncoated; }
bool __fastcall CTCEnemy::AreThingsEnemies(const CThing& a, const CThing& b) { assert(&a==actor(0) && &b==actor(1)); return enemies; }
float CTCPerceiveThing::GetExtendedSightRadius() const { assert(this==reinterpret_cast<CTCPerceiveThing*>(perceptionData)); return 9; }
const CThing* CTCPerceiveThing::GetPerceivedThing() const { assert(this==reinterpret_cast<CTCPerceiveThing*>(perceptionData)); return perceived; }
const CWorldMap& CTCBase::PeekWorldMap() const { return *reinterpret_cast<CWorldMap*>(mapData); }
bool CWorldMap::IsPosInMap(const C3DVector& p) const { assert(&p==&parentPos); ++mapSearches; return inMap; }
CWorld& CTCBase::GetWorld() const { return *reinterpret_cast<CWorld*>(worldData); }
long __fastcall CWorld::GetFrame() { return frame; }
CPlayerManager& CTCBase::GetPlayerManager() { return *reinterpret_cast<CPlayerManager*>(managerData); }
CPlayer& CPlayerManager::GetMainPlayer() { assert(this==reinterpret_cast<CPlayerManager*>(managerData)); return *reinterpret_cast<CPlayer*>(playerData); }
CThingPlayerCreature* CPlayer::GetPControlledCreature() const { return reinterpret_cast<CThingPlayerCreature*>(actor(4)); }
const CThingSearchTools& CTCBase::PeekThingSearchTools() const { return *reinterpret_cast<CThingSearchTools*>(searchData); }
int main() {
    setup();
    static void* runtimeSlots[78];
    bool (PlayerFlag::*readPlayer)() const = &PlayerFlag::Read;
    assert(sizeof(readPlayer)==sizeof(runtimeSlots[77]));
    memcpy(&runtimeSlots[77],&readPlayer,sizeof(readPlayer));
    for (unsigned i=0;i<5;++i) storePtr(characters[i][0],runtimeSlots);
    CPlayerGui::Set(reinterpret_cast<CPlayerGui*>(guiData));
    storePtr(gameData[0x1c/4],managerData);
    storePtr(controller[1],activeSubject);
    storePtr(controller[0x30/4],weights);
    for (unsigned w=0; w<4; ++w) reinterpret_cast<float*>(weights)[0x80/4+w] = float(1u<<w);
    components[0].first = TCI_PERCEIVE_THING;
    components[0].second = reinterpret_cast<CTCBase*>(perceptionData);
    components[1].first = TCI_TURNCOAT;
    components[1].second = reinterpret_cast<CTCBase*>(turncoatData);
    storePtr(characters[0][0x44/4],components);
    storePtr(characters[0][0x48/4],components+2);
    characters[0][0x24/4] = 0x100000;
    storePtr(controller[0x48/4],emptyList);

    for (unsigned bits=0; bits<32768; ++bits) {
        bool script=(bits&1)!=0, deadScript=(bits&2)!=0, tc=(bits&4)!=0;
        turncoated=(bits&8)!=0; enemies=(bits&16)!=0; incapacitated=(bits&32)!=0;
        inMap=(bits&64)!=0; bool hasOld=(bits&128)!=0, oldIsPlayer=(bits&256)!=0;
        bool hasPlayer=(bits&512)!=0, force=(bits&1024)!=0;
        bool candidate=(bits&2048)!=0, excluded=(bits&4096)!=0, last=(bits&8192)!=0, aware=(bits&16384)!=0;
        characters[0][0x30/4] = tc?0x80000000:0;
        setState(1, deadScript ? 13 : 12);
        setState(2, 12);
        for (unsigned i=1; i<5; ++i) characters[i][0x6c/4] = 8;
        characters[2][0x6c/4] = oldIsPlayer?40:8;
        characters[1][0x6c/4] = (bits%3==0)?40:8;
        characters[4][0x6c/4] = 40;
        CThingCreatureBase* old=hasOld?actor(2):0;
        storePtr(controller[0x3c/4],old);
        storePtr(controller[0x44/4],script?actor(1):0);
        storePtr(playerData[0x38/4],hasPlayer?actor(4):0);
        storePtr(characters[0][0xf8/4],last?actor(3):0);
        reinterpret_cast<float*>(perceptionData)[0x18/4]=aware?1.0f:0.0f;
        perceived=actor(3);
        storePtr(emptyList[0],excluded?excludedNode:emptyList);
        storePtr(emptyList[1],excluded?excludedNode:emptyList);
        storePtr(excludedNode[0],emptyList); storePtr(excludedNode[1],emptyList);
        storePtr(excludedNode[3],actor(3));
        head.next=candidate?nodes+3:&head; head.previous=candidate?nodes+3:&head;
        nodes[3].next=&head; nodes[3].previous=&head;
        frame=(bits%5)?1:20;
        characters[0][0x18/4]=0; characters[0][0x1c/4]=0;
        markerUpdates=0; mapSearches=0;
        bool pickedScript=script && !deadScript && !incapacitated && (!tc || !turncoated || enemies);
        CThingCreatureBase* expected=old;
        if (pickedScript) expected=actor(1);
        else if (inMap) {
            if(force || frame%20==0) {
                bool aiCandidate = candidate && !excluded;
                // The real score for both actors starts at one quarter and both are
                // noncombatants. The player factor is 1, the last-attacker factor 4.
                if (hasPlayer && aiCandidate) expected = last ? actor(3) : actor(4);
                else expected = hasPlayer ? actor(4) : (aiCandidate ? actor(3) : 0);
            }
            if(!expected && !excluded && (last||aware)) expected=actor(3);
        }
        reinterpret_cast<CTCTargetingAI*>(controller)->UpdatePBestEnemyCreatureForAttack(force);
        bool mark=expected!=old && ((old && (oldIsPlayer)) || (expected && (characters[indexOf(expected)][0x6c/4]&32)!=0));
        if(controller[0x3c/4]!=reinterpret_cast<unsigned long>(expected) || markerUpdates!=int(mark) || mapSearches!=int(!pickedScript)) {
            printf("case %u target %lu expected %lu marker %d/%d maps %d/%d\n",bits, controller[0x3c/4],reinterpret_cast<unsigned long>(expected),markerUpdates,int(mark),mapSearches,int(!pickedScript));
            return 1;
        }
        checkCounts();
    }
    puts("007f6200_TEST PASS");
    return 0;
}
template void std::vector<const CThing*>::reserve(unsigned);

#else
// Branch oracle and stand-ins from the earlier 007F6200 test. Compile this pass's full production member directly.
#ifdef _MSC_VER
#define _HAS_EXCEPTIONS 0
#endif
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <list>
#ifdef _MSC_VER
typedef unsigned __int64 U64;
#else
typedef unsigned long long U64;
#endif
static long cases=0;
#define CHECK(x) do{if(!(x)){std::fprintf(stderr,"case %ld line %d: %s\n",cases,__LINE__,#x);std::exit(1);}}while(0)
struct C3DVector {float X,Y,Z;C3DVector(float x=0,float y=0,float z=0):X(x),Y(y),Z(z){}C3DVector operator-(const C3DVector&v)const{return C3DVector(X-v.X,Y-v.Y,Z-v.Z);}float GetMagnitude2D()const{return(float)std::sqrt(X*X+Y*Y);}};
struct CThingCreatureBase;struct CTCPerceiveThing;struct CTCTurncoat;
struct CThing {bool dead,incap,enemy,valid,noticed;unsigned long flags;int score;C3DVector pos;U64 uid;CThing():dead(false),incap(false),enemy(true),valid(true),noticed(true),flags(8),score(0),uid(0){}bool IsDead()const{return dead;}unsigned long GetTypeFlags()const{return flags;}const C3DVector&GetPos()const{return pos;}U64 GetUniqueID()const{return uid;}};
template<class T>struct CIntelligentPointer {T*p;CIntelligentPointer(T*q=0):p(q){}T*Get()const{return p;}T*operator->()const{return p;}T&operator*()const{return*p;}CIntelligentPointer&operator=(T*q){p=q;return*this;}};
template<class T>bool operator!=(const CIntelligentPointer<T>&p,int){return p.Get()!=0;}template<class T>bool operator!=(const CIntelligentPointer<T>&p,const T*q){return p.Get()!=q;}template<class T>bool IS_THING_ALIVE(const T&p){return p!=0&&!p->IsDead();}
struct CThingCreatureBase:CThing{CThingCreatureBase*last;CThingCreatureBase():last(0){}CThingCreatureBase*GetPLastAttackedByCreature()const{return last;}};
struct CThingAICreature:CThingCreatureBase{CTCPerceiveThing*perception;CTCTurncoat*turncoat;CThingAICreature():perception(0),turncoat(0){}bool PeekTC(const CTCPerceiveThing**out)const{*out=perception;return perception!=0;}bool PeekTC(const CTCTurncoat**out)const{if(!turncoat)return false;*out=turncoat;return true;}};
struct CThingPlayerCreature:CThingCreatureBase{};
struct CTCPerceiveThing{float radius;bool aware;const CThing*thing;CTCPerceiveThing():radius(8),aware(false),thing(0){}float GetExtendedSightRadius()const{return radius;}bool IsAwareOfThing()const{return aware;}const CThing*GetPerceivedThing()const{return thing;}};
struct CTCTurncoat{bool active;bool IsTurncoated()const{return active;}};
namespace NCreatureMode {bool IsIncapacitated(const CThing&t){return t.incap;}}
struct CTCEnemy {static bool AreThingsEnemies(const CThing&,const CThing&t){return t.enemy;}};
template<class A,class B>B GFDebugPDynamicCast(A a,B){return static_cast<B>(a);}
struct CTargetingDef{float PreferPlayerWeight,PreferNonCombatantsWeight,PreferLastAttackerWeight,PreferCurrentBestEnemyWeight;CTargetingDef():PreferPlayerWeight(1),PreferNonCombatantsWeight(2),PreferLastAttackerWeight(4),PreferCurrentBestEnemyWeight(8){}};
static const CThingAICreature*expected_parent;
struct CThingFilter_In2DRange{const C3DVector&pos;float radius;CThingFilter_In2DRange(const C3DVector&p,float r):pos(p),radius(r){}bool operator()(const CThing&t)const{float x=t.pos.X-pos.X,y=t.pos.Y-pos.Y;return x*x+y*y<=radius*radius;}};
struct CThingFilter_IsValidAttackTargetForCreature{const std::vector<const CThing*>&excluded;bool awareness;CThingFilter_IsValidAttackTargetForCreature(const CThingAICreature&p,const std::vector<const CThing*>&e,bool a):excluded(e),awareness(a){CHECK(&p==expected_parent);}bool operator()(const CThingCreatureBase&t)const{if(!t.valid||(awareness&&!t.noticed))return false;for(unsigned i=0;i<excluded.size();++i)if(excluded[i]==&t)return false;return true;}};
template<class A,class B>struct CFilter_Bind2{const A&a;const B&b;CFilter_Bind2(const A&x,const B&y):a(x),b(y){}template<class T>bool operator()(const T&t)const{return a(t)&&b(t);}};
template<class A,class B>CFilter_Bind2<A,B>GFFilter_Bind2(const A&a,const B&b){return CFilter_Bind2<A,B>(a,b);}
struct CThingCompare_BestCreatureToAttack{CThingCompare_BestCreatureToAttack(const CThingCreatureBase&p,const CThing*,float a,float b,float c,float d){CHECK(&p==expected_parent&&a==1&&b==2&&c==4&&d==8);}template<class T>T*operator()(T*a,T*b)const{if(!a)return b;if(!b)return a;return a->score>b->score?a:b;}};
struct CThingSearchTools{std::vector<CThingAICreature*>pool;mutable int searches;CThingSearchTools():searches(0){}template<class F,class C,class T>bool GetPBestLeafThing(const F&filter,const C&compare,T**out)const{++searches;T*best=0;for(unsigned i=0;i<pool.size();++i)if(filter(*pool[i]))best=compare(best,pool[i]);*out=best;return best!=0;}};
struct CPlayer{CThingPlayerCreature*controlled,*player;CThingPlayerCreature*GetPControlledCreature()const{return controlled;}CThingPlayerCreature*GetPPlayerCharacter()const{return player;}};
struct CPlayerManager{CPlayer p;CPlayer&GetMainPlayer(){return p;}};
struct CMainGameComponent{static CMainGameComponent*current;CPlayerManager pm;static CMainGameComponent*Get(){return current;}CPlayerManager&GetPlayerManager(){return pm;}static long GetConstantFPS(){return 4;}};CMainGameComponent*CMainGameComponent::current=0;
struct CWorld{long frame;long GetFrame()const{return frame;}};
struct CWorldMap{bool in;bool IsPosInMap(const C3DVector&)const{return in;}};
struct CPlayerGui{int updates;static CPlayerGui instance;static CPlayerGui&Get(){return instance;}void UpdateMiniMapMarkers(bool full){CHECK(!full);++updates;}};CPlayerGui CPlayerGui::instance;
struct CTCTargetingAI{CThingAICreature&parent;CIntelligentPointer<CThingCreatureBase>PBestEnemyCreatureForAttack,PScriptTargetOverride;std::list<CIntelligentPointer<CThing> >ThingsToNotAttack;CWorld world;CWorldMap map;CThingSearchTools tools;CTargetingDef def;CTCTargetingAI(CThingAICreature&p):parent(p){}CThingAICreature&GetParentThing(){return parent;}const CWorldMap&PeekWorldMap()const{return map;}CWorld&GetWorld(){return world;}const CTargetingDef&GetTargetingDef()const{return def;}CPlayerManager&GetPlayerManager(){return CMainGameComponent::current->pm;}const CThingSearchTools&PeekThingSearchTools()const{return tools;}void UpdatePBestEnemyCreatureForAttack(bool);};

template<class A,class B>B GFDebugDynamicCast(A a,B){return static_cast<B>(a);}
#define FABLE_TEST_TARGET_UPDATE_STANDINS
#include "007f6200.cpp"

static bool eligible(const CThingCreatureBase*t,const CThing*excluded,bool awareness,bool range){return t&&t->valid&&(!awareness||t->noticed)&&t!=excluded&&(!range||(t->pos.X*t->pos.X+t->pos.Y*t->pos.Y<=64));}
static bool live(const CThing*t){return t&&!t->dead;}
int main(){
 for(unsigned bits=0;bits<32768;++bits){
  ++cases;CThingAICreature parent,ai;CThingCreatureBase old,script,last,perceived;CThingPlayerCreature player,controlled;CTCPerceiveThing perception;CTCTurncoat turncoat;CMainGameComponent game;CMainGameComponent::current=&game;CTCTargetingAI state(parent);expected_parent=&parent;CPlayerGui::instance.updates=0;
  parent.perception=&perception;turncoat.active=(bits&2)!=0;parent.turncoat=(bits&1)?&turncoat:0;state.map.in=(bits&4)!=0;
  state.PScriptTargetOverride=(bits&8)?&script:0;script.dead=(bits&16)!=0;script.incap=(bits&32)!=0;script.enemy=(bits&64)!=0;
  old.dead=(bits&128)!=0;old.flags=(bits&256)?40:8;CThingCreatureBase*old_ptr=(bits&512)?&old:0;state.PBestEnemyCreatureForAttack=old_ptr;
  player.dead=(bits&1024)!=0;player.noticed=(bits&2048)!=0;player.score=6;player.flags=40;game.pm.p.player=(bits&4096)?&player:0;game.pm.p.controlled=&controlled;
  ai.score=(bits&8192)?8:4;ai.valid=(bits&16384)!=0;ai.pos.X=(bits%5==0)?16:4;state.tools.pool.push_back(&ai);
  controlled.pos.X=(float)((bits%4)*8);parent.uid=((U64)1<<32)+(bits%9);state.world.frame=(long)(bits%13);bool force=(bits%7)==0;
  parent.last=(bits%3)?&last:0;last.dead=(bits%5)==1;last.valid=(bits%7)!=1;last.noticed=false;
  perception.aware=(bits%3)==0;perception.thing=(bits%5)?&perceived:0;perceived.dead=(bits%7)==2;perceived.valid=(bits%11)!=3;perceived.flags=(bits%4)?8:0;perceived.noticed=false;
  const CThing*excluded=bits%6==0?static_cast<const CThing*>(&ai):bits%6==1?static_cast<const CThing*>(&player):bits%6==2?static_cast<const CThing*>(&last):bits%6==3?static_cast<const CThing*>(&perceived):0;
  if(excluded){state.ThingsToNotAttack.push_back(CIntelligentPointer<CThing>(0));state.ThingsToNotAttack.push_back(CIntelligentPointer<CThing>(const_cast<CThing*>(excluded)));}
  CThingCreatureBase*expected=old_ptr;int searches=0;
  bool scripted=(bits&8)&&!script.dead&&!script.incap&&(!(parent.turncoat&&turncoat.active)||script.enemy);
  if(scripted)expected=&script;
  else if(state.map.in){
   unsigned long period=4*(1+4*(bits%4));bool refresh=force||((parent.uid+(unsigned long)state.world.frame)%period==0);
   if(refresh){++searches;expected=0;if(eligible(&ai,excluded,true,true))expected=&ai;CThingPlayerCreature*pp=game.pm.p.player;if(live(pp)&&eligible(pp,excluded,true,true)&&(!expected||expected->score<=pp->score))expected=pp;}
   if(!live(expected)&&live(parent.last)&&eligible(parent.last,excluded,false,false))expected=parent.last;
   if(!live(expected)&&perception.aware&&live(perception.thing)&&(perceived.flags&8)&&eligible(&perceived,excluded,false,false))expected=&perceived;
  }
  int updates=(expected!=old_ptr&&((live(old_ptr)&&(old_ptr->flags&32))||(live(expected)&&(expected->flags&32))))?1:0;
  state.UpdatePBestEnemyCreatureForAttack(force);
  CHECK(state.PBestEnemyCreatureForAttack.Get()==expected);CHECK(state.tools.searches==searches);CHECK(CPlayerGui::instance.updates==updates);CHECK(state.PScriptTargetOverride.Get()==((bits&8)?&script:0));CHECK(state.ThingsToNotAttack.size()==(excluded?2u:0u));
 }
 CHECK(cases==32768);std::puts("007f6200_TEST PASS");return 0;
}
#endif
