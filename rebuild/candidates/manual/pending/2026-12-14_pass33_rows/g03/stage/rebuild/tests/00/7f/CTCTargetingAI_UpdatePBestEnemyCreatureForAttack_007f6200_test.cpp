#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISINMELEEASATTACKED
#define FABLE_RETAIL_TARGETINGAI_FILTER_LINK_PASS33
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
#define FABLE_RETAIL_TARGETINGAI_FILTER_CTOR_PASS32
#define FABLE_RETAIL_TARGETINGAI_FILTER_PREDICATE_PASS32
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
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
#define FABLE_RETAIL_IS_THING_ALIVE
struct TargetObserver;
#define protected protected: friend struct ::TargetObserver; protected
#define private private: friend struct ::TargetObserver; private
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
#undef protected
#undef private
#include <assert.h>
#include <stdio.h>
#include <string.h>

static unsigned long characters[5][96], defs[5][80], baseDefs[5][32];
static unsigned long indexByCharacter[5], managerToken[64];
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
inline CCharString::CCharString(const char* s, long n) {
    assert(!strcmp(s,"CCreatureDef") && n == -1);
    PStringData = reinterpret_cast<CCharStringData*>(const_cast<char*>(s));
}
inline CCharString::~CCharString() {}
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
#ifndef FABLE_TEST_WITH_TARGETING_OWNERS
inline CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    assert(this == reinterpret_cast<CDefinitionManager*>(&managerToken) && index >= 100 && index < 105);
    unsigned i = index - 100;
    void* address = defs[i];
    ++defs[i][1];
    CDefPointer<CDefClassBase> handle;
    memcpy(&handle,&address,sizeof(address));
    return handle;
}
#endif
namespace NCreatureAI {
inline bool __fastcall IsAwareOfThingMoreGenerous(const CThingAICreature* from, const CThing* thing, bool flag) {
    assert(from == actor(0) && !flag);
    return (passes[indexOf(thing)] & 1) != 0;
}
}
inline bool CThingFilter_EnemyCreature::operator()(const CThing& thing) const {
    assert(&SourceThing == actor(0));
    return (passes[indexOf(&thing)] & 2) != 0;
}
#ifndef FABLE_TEST_WITH_TARGETING_OWNERS
inline bool CThingFilter_IsAICreatureWillingToAttack::operator()(const CThingCreatureBase& thing) const {
    assert(&SourceCreature == actor(0));
    return (passes[indexOf(&thing)] & 4) != 0;
}
#endif
inline bool CThingFilter_IsNot::operator()(const CThing& thing) const {
    assert(&Thing == actor(0));
    return &thing != actor(0) && (passes[indexOf(&thing)] & 8) != 0;
}
#ifndef FABLE_TEST_WITH_TARGETING_OWNERS
inline bool CThingFilter_IsNotList::operator()(const CThing& thing) const {
    assert(PNotList && !PNotList2);
    for (unsigned i=0; i<PNotList->size(); ++i) if ((*PNotList)[i] == &thing) return false;
    return (passes[indexOf(&thing)] & 16) != 0;
}
#endif
#ifndef FABLE_TEST_WITH_TARGETING_OWNERS
inline bool CThingFilter_IsThingAbleToBeEngagedInCombat::operator()(const CThing& thing) const {
    return (passes[indexOf(&thing)] & 32) != 0;
}
#endif
inline bool CThingFilter_In2DRange::operator()(const CThing& thing) const {
    assert(Range == 9 && Pos.X == 3 && Pos.Y == 4);
    return inRange[indexOf(&thing)];
}
#ifndef FABLE_TEST_WITH_TARGETING_OWNERS
inline const std::list<CClass*>& CThingSearchTools::PeekTypeList(long id) const {
    assert(id == 1);
    return *reinterpret_cast<const std::list<CClass*>*>(&listHeader);
}
#endif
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

static unsigned long controller[20], perceptionData[40], turncoatData[20], gameData[16], managerData[8],
                     playerData[128], mapData[4], worldData[4], searchData[4], guiData[4], weights[40];
static const C3DVector parentPos(3,4,5), controlledPos(12,4,5), candidatePos(12,4,-4);
class PlayerFlag {
public:
    bool Read() const { return (characters[indexOf(this)][0x6c/4] & 32) != 0; }
};
inline bool CThingCreatureBase::IsInMeleeAsAttacked() const { return false; }
static bool inMap, incapacitated, turncoated, enemies;
static int frame, markerUpdates, mapSearches;
static CThing* perceived;
static CThingAICreature* activeSubject = actor(0);
static std::pair<ETCInterfaceType,CTCBase*> components[2];
static unsigned long emptyList[2], excludedNode[4];
static void storePtr(unsigned long& field, const void* p) { field = reinterpret_cast<unsigned long>(p); }

inline CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* p) { PData = reinterpret_cast<CBaseObjectPointer*>(p); }

CMainGameComponent* CMainGameComponent::PMainGameComponent = reinterpret_cast<CMainGameComponent*>(gameData);
long CMainGameComponent::ConstantFPS = 4;
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass = CCountedPointer<CPlayerGui>();
template<> void CCountedPointer<CPlayerGui>::Reset(CPlayerGui* data) { Data = data; Info = 0; }
inline void CPlayerGui::UpdateMiniMapMarkers(bool full) { assert(!full && this == reinterpret_cast<CPlayerGui*>(guiData)); ++markerUpdates; }

inline const C3DVector& CThing::GetPos() const {
    if (this == actor(0)) return parentPos;
    if (this == actor(3)) return candidatePos;
    assert(this == actor(4));
    return controlledPos;
}
inline bool __fastcall NCreatureMode::IsIncapacitated(const CThing& t) { assert(&t==actor(1)); return incapacitated; }
#ifndef FABLE_TEST_WITH_TARGETING_OWNERS
inline bool CTCTurncoat::IsTurncoated() const { assert(this == reinterpret_cast<CTCTurncoat*>(turncoatData)); return turncoated; }
#endif
inline bool __fastcall CTCEnemy::AreThingsEnemies(const CThing& a, const CThing& b) { assert(&a==actor(0) && &b==actor(1)); return enemies; }
inline float CTCPerceiveThing::GetExtendedSightRadius() const { assert(this==reinterpret_cast<CTCPerceiveThing*>(perceptionData)); return 9; }
inline const CThing* CTCPerceiveThing::GetPerceivedThing() const { assert(this==reinterpret_cast<CTCPerceiveThing*>(perceptionData)); return perceived; }
inline const CWorldMap& CTCBase::PeekWorldMap() const { return *reinterpret_cast<CWorldMap*>(mapData); }
inline bool CWorldMap::IsPosInMap(const C3DVector& p) const { assert(&p==&parentPos); ++mapSearches; return inMap; }
inline CWorld& CTCBase::GetWorld() const { return *reinterpret_cast<CWorld*>(worldData); }
inline long __fastcall CWorld::GetFrame() { return frame; }
inline CPlayerManager& CTCBase::GetPlayerManager() { return *reinterpret_cast<CPlayerManager*>(managerData); }
inline CPlayer& CPlayerManager::GetMainPlayer() { assert(this==reinterpret_cast<CPlayerManager*>(managerData)); return *reinterpret_cast<CPlayer*>(playerData); }
inline CThingPlayerCreature* CPlayer::GetPControlledCreature() const { return reinterpret_cast<CThingPlayerCreature*>(actor(4)); }
inline const CThingSearchTools& CTCBase::PeekThingSearchTools() const { return *reinterpret_cast<CThingSearchTools*>(searchData); }
// Only the separate /Od fixture needs to take the observer addresses.
struct TargetObserver {
    template<class T> static void require(T f){assert(f!=0);}
    static void check(){
        CCharString probe("CCreatureDef",-1);
        CBaseIntelligentPointer pointer;
        require(static_cast<CDefPointer<CDefClassBase> (CDefinitionManager::*)(long)>(&CDefinitionManager::GetPDefFromGlobalIndex));
        require(&NCreatureAI::IsAwareOfThingMoreGenerous);
        bool (CThingFilter_EnemyCreature::*enemy)(const CThing&) const = &CThingFilter_EnemyCreature::operator(); require(enemy);
        require(&CThingFilter_IsAICreatureWillingToAttack::operator());
        require(&CThingFilter_IsNot::operator());
        require(&CThingFilter_IsNotList::operator());
        require(&CThingFilter_IsThingAbleToBeEngagedInCombat::operator());
        require(&CThingFilter_In2DRange::operator());
        require(&CThingSearchTools::PeekTypeList);
        require(&CThingCreatureBase::IsInMeleeAsAttacked);
        require(&CBaseIntelligentPointer::GetPItem);
        require(&CBaseIntelligentPointer::SetPItem);
        require(&CCountedPointer<CPlayerGui>::Reset);
        require(&CPlayerGui::UpdateMiniMapMarkers);
        require(&CThing::GetPos);
        require(&NCreatureMode::IsIncapacitated);
        require(&CTCTurncoat::IsTurncoated);
        require(&CTCEnemy::AreThingsEnemies);
        require(&CTCPerceiveThing::GetExtendedSightRadius);
        require(&CTCPerceiveThing::GetPerceivedThing);
        require(&CTCBase::PeekWorldMap);
        require(&CWorldMap::IsPosInMap);
        require(&CTCBase::GetWorld);
        require(&CWorld::GetFrame);
        require(&CTCBase::GetPlayerManager);
        require(static_cast<CPlayer& (CPlayerManager::*)()>(&CPlayerManager::GetMainPlayer));
        require(&CPlayer::GetPControlledCreature);
        require(&CTCBase::PeekThingSearchTools);
    }
};
int main() {
    TargetObserver::check();
    setup();
#ifdef FABLE_TEST_WITH_TARGETING_OWNERS
    static unsigned long defRows[5][4],turnDefinition[24],worldManager[8],typeLists[10];
    static unsigned long* globalDefinitions[105];
    for(int j=0;j<5;++j){
        storePtr(defRows[j][3],defs[j]);
        globalDefinitions[100+j]=defRows[j];
    }
    storePtr(managerToken[0xa4/4],globalDefinitions);
    storePtr(turncoatData[0x14/4],turnDefinition);
    reinterpret_cast<unsigned char*>(turnDefinition)[0x25]=1;
    storePtr(searchData[2],worldManager);
    storePtr(worldManager[1],typeLists);
    storePtr(typeLists[5],&head);
#endif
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
#ifdef FABLE_TEST_WITH_TARGETING_OWNERS
        reinterpret_cast<unsigned char*>(turncoatData)[0x2c]=(bits&8)!=0;
#endif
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
