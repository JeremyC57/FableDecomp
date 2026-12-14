#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <new>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"

// Unreached virtual services shared with the script vector fixture.
bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
bool CScriptThing::IsOpenDoor() const { abort(); }
bool CScriptThing::IsSneaking() const { abort(); }
bool CScriptThing::IsSummonedCreature() const { abort(); }
bool CScriptThing::IsUnconscious() const { abort(); }
bool CScriptThing::IsUsable() const { abort(); }
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const { abort(); }
bool CScriptThing::MsgHitEnemyWithBareHands() const { abort(); }
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithBareHands() const { abort(); }
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithRangedWeapon() const { abort(); }
long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
bool CScriptThing::MsgIsKicked() const { abort(); }
bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
bool CScriptThing::MsgOpenedChest() const { abort(); }
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedFlourish() const { abort(); }
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
void CScriptThing::SetAsUsable(bool) { abort(); }
void CScriptThing::SetDataString(const CCharString&) { abort(); }
void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
void CScriptThing::UpdateThingAttachment() { abort(); }
void CScriptThing::DecrementScriptCounter() { abort(); }
bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
float CScriptThing::GetAngleXY() const { abort(); }
CCharString CScriptThing::GetCurrentMapName() const { abort(); }
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
CCharString CScriptThing::GetDefName() const { abort(); }
C3DVector CScriptThing::GetFocalPos() const { abort(); }
CCharString CScriptThing::GetHomeMapName() const { abort(); }
C3DVector CScriptThing::GetHomePos() const { abort(); }
const CCharString& CScriptThing::GetName() const { abort(); }
FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { abort(); }
long CScriptThing::GetScriptCounter() { abort(); }
void CScriptThing::IncrementScriptCounter() { abort(); }
bool CScriptThing::IsAwareOfHero() const { abort(); }
bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
bool CScriptThing::IsDead() const { abort(); }
bool CScriptThing::IsNull() const { abort(); }
bool CScriptThing::IsAlive() const { abort(); }
CCharString CScriptThing::GetDataString() const { abort(); }
const C3DVector& CScriptThing::GetPos() const { abort(); }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
class CGameScriptInterface {
public:
    virtual bool GetFollowingEntityList(const CScriptThing&,std::vector<CScriptThing>&)const;
};
struct Count {long refs; void (__fastcall *del)(void*);void* data;};
struct Handle {void* vt;CScriptThing* item;Count* info;};
struct Component {long type;void* pointer;};
struct Binding {class CThing* ptr;long refs;};
struct Node {Node *next,*prev;void* vt;Binding* link;};
class CTCFollowed {
public:
    unsigned words[3];Node* head;
protected: void CullNullFollowers();
};
static unsigned culls, visits, lookups, comparisons;
static CTCFollowed group;
void CTCFollowed::CullNullFollowers()
{
    assert(this==&group && !culls++);
    for(Node* n=head->next;n!=head;n=n->next) {
        if(!n->link) {n->prev->next=n->next;n->next->prev=n->prev;}
    }
}
class CThing {
public:
    unsigned words[0x44/4];
    Component *first,*last,*end;
    unsigned tail[24];
    CScriptThing GetScriptThing() const;
};
static CThing entities[8],owner;
static CThing* selected;
static Handle handles[8];
static Count counts[8];
CScriptThing CThing::GetScriptThing()const
{
    ++lookups;
    assert(this>=entities && this<entities+8);
    return *reinterpret_cast<const CScriptThing*>(handles+(this-entities));
}
CThing* CScriptThing::GetPThing()const { ++visits;return selected; }
bool CScriptThing::IsEqualTo(const CScriptThing& other)const { ++comparisons;return this==&other; }
namespace std {
template<> void vector<CScriptThing>::_M_insert_overflow(CScriptThing*, const CScriptThing&, const __false_type&, size_type,bool)
{
    abort();
}
}
struct Output {CScriptThing *begin,*end,*limit;};
static void __fastcall drop(void*){abort();}
int main()
{
    Handle blank={0};
    CScriptThing leader(*reinterpret_cast<CScriptThing*>(&blank));
    for(int j=0;j<8;++j){
        handles[j].item=new CScriptThing(leader);
        handles[j].info=counts+j;
        counts[j].refs=1;
        counts[j].del=drop;
        counts[j].data=handles[j].item;
    }
    Component tc[3]={{9,0},{0xbc,&group},{0xc3,0}};
    owner.first=tc;owner.last=owner.end=tc+3;
    unsigned long component[6]={0};
    const CGameScriptInterface* script=reinterpret_cast<const CGameScriptInterface*>(component);
    for(unsigned i=0;i<8192;++i){
        unsigned mode=i%8;
        selected=mode?&owner:0;
        owner.words[0x34/4]=mode>2?0x10000000:0;
        reinterpret_cast<unsigned char*>(&owner)[0x91]=mode==1;
        culls=visits=lookups=comparisons=0;
        bool active=mode>2;
        Node nodes[18];
        Binding links[18];
        unsigned n=(i/8)%17,prior=(i/136)%5;
        group.head=nodes;
        bool seen[8]={false};
        unsigned expected[8], count=0, calls=0;
        union Storage { unsigned words[3]; char bytes[12]; } storage[8];
        Output out;
        out.begin=out.end=reinterpret_cast<CScriptThing*>(storage);
        out.limit=out.begin+8;
        for(unsigned k=0;k<prior;++k){
            expected[count++]=k;
            seen[k]=true;
            new(out.end++)CScriptThing(*reinterpret_cast<const CScriptThing*>(handles+k));
        }
        for(unsigned j=0;j<=n;++j){
            nodes[j].next=nodes+(j==n?0:j+1);nodes[j].prev=nodes+(j?j-1:n);
            if(!j)continue;
            unsigned id=(i*3+j*(1+(i/5)%7))%8;
            links[j].ptr=entities+id;links[j].refs=4;
            nodes[j].link=((j+i)%7)?links+j:0;
            if(active && nodes[j].link){
                ++calls;
                if(!seen[id]){seen[id]=true;expected[count++]=id;++calls;}
            }
        }
        bool changed=script->CGameScriptInterface::GetFollowingEntityList(leader,*reinterpret_cast<std::vector<CScriptThing>*>(&out));
        assert(changed==(count>prior) && out.end==out.begin+count && visits==1);
        assert(culls==active && lookups==calls);
        for(unsigned pos=0;pos<count;++pos){
            const Handle& h=*reinterpret_cast<Handle*>(out.begin+pos);
            assert(h.item==handles[expected[pos]].item && h.info==counts+expected[pos] && h.info->refs==2);
            (out.begin+pos)->CScriptThing::~CScriptThing();
        }
        for(int l=0;l<8;++l)assert(counts[l].refs==1);
    }
    for(int k=0;k<8;++k)delete handles[k].item;
    puts("008a80f0_TEST PASS 8192 null, dead, missing, empty and duplicate follower cases");
    return 0;
}
