#define TEST_ADDRESS "007f6d70"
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
#ifndef FABLE_TEST_LINK_SUBJECT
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
#ifndef FABLE_TEST_LINK_SUBJECT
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
    assert(PNotList == &exclusions && !PNotList2);
    return (passes[indexOf(&thing)] & 16) != 0;
}
bool CThingFilter_IsThingAbleToBeEngagedInCombat::operator()(const CThing& thing) const {
    return (passes[indexOf(&thing)] & 32) != 0;
}
bool CThingFilter_In2DRange::operator()(const CThing& thing) const {
    assert(Range == 9 && Pos.X == 3 && Pos.Y == 4);
    return inRange[indexOf(&thing)];
}
template<> CThingAICreature* CThingCompare_BestCreatureToAttack::operator()<CThingAICreature>(CThingAICreature* a, CThingAICreature* b) const {
    assert(&Targeter == actor(0) && !PCurrentBestTargetForAttack && b);
    return (!a || indexOf(b)>indexOf(a)) ? b : a;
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
int main() {
    setup();
    for (unsigned configuration=0; configuration<8; ++configuration) {
        bool srcGhost=(configuration&1)!=0, dstGhost=(configuration&2)!=0, checkAwareness=(configuration&4)!=0;
        setGhost(0,srcGhost);
        setGhost(1,dstGhost);
        CThingFilter_IsValidAttackTargetForCreature filter(*actor(0), exclusions, checkAwareness);
        for (unsigned mask=0; mask<64; ++mask) {
            passes[1] = mask;
            bool passedAll = (mask | (checkAwareness ? 0 : 1)) == 63;
            unsigned before = queried;
            assert(filter(*actor(1)) == (passedAll && srcGhost == dstGhost));
            assert(queried == before + (passedAll ? 1 : 0));
            checkCounts();
        }
    }
    for (unsigned i=0; i<5; ++i) setGhost(i,false);
    CThingFilter_IsValidAttackTargetForCreature valid(*actor(0),exclusions,true);
    CThingFilter_In2DRange range(C3DVector(3,4,5),9);
    CFilter_Bind2<CThingFilter_In2DRange,CThingFilter_IsValidAttackTargetForCreature> both(range,valid);
    CThingCompare_BestCreatureToAttack better(*actor(0),0,0,0,0,0);
    CThingSearchTools* search = reinterpret_cast<CThingSearchTools*>(&graphIndex);
    for (unsigned scenario=0; scenario<64; ++scenario) {
        for (unsigned i=0;i<5;++i) { setState(i,12); inRange[i]=true; passes[i]=63; }
        inRange[4] = (scenario & 1) != 0;
        passes[4] = (scenario & 2) ? 63 : 62;
        setState(3,(scenario & 4) ? 12 : 13);
        setState(2,(scenario & 8) ? 12 : 44);
        setState(1,(scenario & 16) ? 12 : 8);
        if (scenario & 32) head.next = &head; else head.next = nodes;
        CThingAICreature* expected = 0;
        if (!(scenario & 32)) {
            if (scenario & 16) expected=actor(1);
            if (scenario & 8) expected=actor(2);
            if (scenario & 4) expected=actor(3);
            if ((scenario & 3)==3) expected=actor(4);
        }
        CThingAICreature* actual = actor(0);
        assert(search->GetPBestLeafThing(both,better,&actual) == (expected != 0));
        assert(actual == expected);
        checkCounts();
    }
    puts(TEST_ADDRESS "_TEST PASS");
}
