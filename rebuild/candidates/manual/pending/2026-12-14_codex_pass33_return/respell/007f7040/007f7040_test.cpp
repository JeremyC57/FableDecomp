#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_SINGLETON_SET
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
struct TargetObserver;
#define protected protected: friend struct ::TargetObserver; protected
#define private private: friend struct ::TargetObserver; private
#define FABLE_RETAIL_TARGETINGAI_FILTER_CTOR_PASS32
#include "007f7040.cpp"
#include "engine/CDefinitionManager.h"
#undef protected
#undef private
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
inline CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    assert(this == reinterpret_cast<CDefinitionManager*>(&managerToken) && index >= 100 && index < 105);
    unsigned i = index - 100;
    void* address = defs[i];
    ++defs[i][1];
    CDefPointer<CDefClassBase> handle;
    memcpy(&handle,&address,sizeof(address));
    return handle;
}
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
inline bool CThingFilter_IsAICreatureWillingToAttack::operator()(const CThingCreatureBase& thing) const {
    assert(&SourceCreature == actor(0));
    return (passes[indexOf(&thing)] & 4) != 0;
}
inline bool CThingFilter_IsNot::operator()(const CThing& thing) const {
    assert(&Thing == actor(0));
    return &thing != actor(0) && (passes[indexOf(&thing)] & 8) != 0;
}
inline bool CThingFilter_IsNotList::operator()(const CThing& thing) const {
    assert(PNotList && !PNotList2);
    for (unsigned i=0; i<PNotList->size(); ++i) if ((*PNotList)[i] == &thing) return false;
    return (passes[indexOf(&thing)] & 16) != 0;
}
inline bool CThingFilter_IsThingAbleToBeEngagedInCombat::operator()(const CThing& thing) const {
    return (passes[indexOf(&thing)] & 32) != 0;
}
inline bool CThingFilter_In2DRange::operator()(const CThing& thing) const {
    assert(Range == 9 && Pos.X == 3 && Pos.Y == 4);
    return inRange[indexOf(&thing)];
}
inline const std::list<CClass*>& CThingSearchTools::PeekTypeList(long id) const {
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

static const C3DVector parentPos(3,4,5), controlledPos(12,4,5), candidatePos(12,4,-4);
class PlayerFlag {
public:
    bool Read() const { return (characters[indexOf(this)][0x6c/4] & 32) != 0; }
};
inline bool CThingCreatureBase::IsInMeleeAsAttacked() const { return false; }
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
inline const C3DVector& CThing::GetPos() const {
    if (this == actor(0)) return parentPos;
    if (this == actor(3)) return candidatePos;
    return controlledPos;
}
struct TargetObserver {
    template<class T> static void require(T f){assert(f!=0);}
    static void check(){
        CCharString probe("CCreatureDef",-1);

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

        require(&CThing::GetPos);
    }
};
int main(){
    TargetObserver::check();
    setup();
    static void* runtimeSlots[78];
    bool (PlayerFlag::*readPlayer)() const = &PlayerFlag::Read;
    memcpy(&runtimeSlots[77],&readPlayer,sizeof(readPlayer));
    for (unsigned i=0;i<5;++i){
        characters[i][0]=reinterpret_cast<unsigned long>(runtimeSlots);
        characters[i][0x6c/4]=8;
    }
    unsigned long storage[16]={0};
    const CThingSearchTools* service=reinterpret_cast<const CThingSearchTools*>(storage);
    for(unsigned bits=0;bits<4096;++bits){
        CThingAICreature* expected=0;
        for(unsigned k=1;k<=4;++k){
            inRange[k]=(bits&(1<<(k-1)))!=0;
            passes[k]=(bits&(16<<(k-1)))?63:62;
            setGhost(k,(bits&(256<<(k-1)))!=0);
            if(inRange[k]&&passes[k]==63&&!(bits&(256<<(k-1))))expected=actor(k);
        }
        CThingFilter_IsValidAttackTargetForCreature valid(*actor(0),exclusions,true);
        CThingFilter_In2DRange range(parentPos,9);
        CThingCompare_BestCreatureToAttack rank(*actor(0),0,1,1,1,1);
        CThingAICreature* selected=actor(0);
        bool found=service->GetPBestLeafThing(GFFilter_Bind2(range,valid),rank,&selected);
        assert(found==(expected!=0)&&selected==expected);
        checkCounts();
    }
    puts("4096 cases 007f7040_TEST PASS");
    return 0;
}
