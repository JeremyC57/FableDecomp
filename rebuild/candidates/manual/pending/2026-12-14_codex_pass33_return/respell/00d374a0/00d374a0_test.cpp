#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_FIREHEART_INIT_PASS33
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_FIREHEART_VILLAGER_PASS33
#include "engine/EScriptAIPriority.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_FireHeartScript.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_text.h"
#include "engine/fable_script_fade.h"
float FABLE_FASTCALL GetSquaredDistanceBetweenThings(const CScriptThing&, const CScriptThing&);

typedef NScript::CQ_FireHeartScript Quest;
typedef Quest::CFH_Villager Entity;

#include "engine/C3DVector.h"
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
struct Thing { void** table; void* data; void* info; };
static unsigned long *storage, parent[sizeof(Quest)/4];
static Quest* script=reinterpret_cast<Quest*>(parent);
static void* gameSlots[920];
static void* game=gameSlots;
static void* actorSlots[79];
static Thing hero;
static int ready, nearDad, stop, polls, frames, step, strings, ctors, drops;
static void at(bool ok,int line)
{
    if (!ok) { printf("failure %d, step %d, polls %d, stop %d, ready %d near %d\n",line,step,polls,stop,ready,nearDad); exit(1); }
}
#define check(x) at((x),__LINE__)
static bool same(const CCharString& s,const char* text)
{
    return strcmp(*reinterpret_cast<const char* const*>(&s),text)==0;
}
inline CCharString::CCharString(const char* p,long n):PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(p))) {check(n==-1);++strings;}
inline CCharString::~CCharString(){--strings;}
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline bool CScriptThing::IsAlive()const{abort();}
template<class T> struct ServiceTable:T {virtual ~ServiceTable() {}};
template struct ServiceTable<CScriptThing>;
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
#endif
// Unused script slots are supplied only in the isolated test.
#ifndef FABLE_TEST_WITH_SCRIPT_SLOTS
inline void CScriptThing::DecrementScriptCounter() { abort(); }
inline bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
inline float CScriptThing::GetAngleXY() const { abort(); }
inline CCharString CScriptThing::GetCurrentMapName() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
#endif
inline CCharString CScriptThing::GetDefName() const { abort(); }
inline C3DVector CScriptThing::GetFocalPos() const { abort(); }
inline CCharString CScriptThing::GetHomeMapName() const { abort(); }
inline C3DVector CScriptThing::GetHomePos() const { abort(); }
inline const CCharString& CScriptThing::GetName() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CThing* CScriptThing::GetPThing() const { abort(); }
#endif
inline FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { abort(); }
inline long CScriptThing::GetScriptCounter() { abort(); }
inline void CScriptThing::IncrementScriptCounter() { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsAwareOfHero() const { abort(); }
#endif
inline bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsDead() const { abort(); }
#endif
inline bool CScriptThing::IsNull() const { abort(); }
inline bool CScriptThing::IsOpenDoor() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsSneaking() const { abort(); }
#endif
inline bool CScriptThing::IsSummonedCreature() const { abort(); }
inline bool CScriptThing::IsUnconscious() const { abort(); }
inline bool CScriptThing::IsUsable() const { abort(); }
inline bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
inline bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
inline bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
inline bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const { abort(); }
inline bool CScriptThing::MsgHitEnemyWithBareHands() const { abort(); }
inline bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { abort(); }
inline bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { abort(); }
inline bool CScriptThing::MsgHitFriendWithBareHands() const { abort(); }
inline bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { abort(); }
inline bool CScriptThing::MsgHitFriendWithRangedWeapon() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
#endif
inline bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgIsKicked() const { abort(); }
#endif
inline bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
inline bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
inline bool CScriptThing::MsgOpenedChest() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
#endif
inline bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
inline bool CScriptThing::MsgPerformedFlourish() const { abort(); }
inline bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
inline bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
inline bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
inline bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
inline bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
#endif
inline CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
inline void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline void CScriptThing::SetAsUsable(bool) { abort(); }
#endif
inline void CScriptThing::SetDataString(const CCharString&) { abort(); }
inline void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
#endif
inline void CScriptThing::UpdateThingAttachment() { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsEqualTo(const CScriptThing&) const { abort(); }
#endif
inline bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
inline CCharString CScriptThing::GetDataString() const { abort(); }
inline const C3DVector& CScriptThing::GetPos() const { abort(); }
#endif

static Thing* me;
static bool speaking[6];
static int id;

static int initStep;
static char initText[16];
static Thing villagers[6];
static CCharString* __fastcall dataString(void* t,void*,CCharString* dest)
{
    check(t==(void*)me && !initStep++);
    return new(dest) CCharString(initText);
}
inline long FABLE_FASTCALL GFCharStringToInt(const CCharString& s)
{
    check(initStep++==1 && same(s,initText));
    return atoi(initText);
}
static void __fastcall pushable(void* g,void*,CScriptThing thing,bool allowed)
{
    Thing* received=reinterpret_cast<Thing*>(&thing);
    check(g==&game && !allowed && initStep++==2);
    check(received!=me && received->data==me->data && received->info==me->info);
    check(!speaking[id] && villagers[id].data==me->data && villagers[id].info==me->info);
    if(me->info)check(static_cast<CCPPointerInfo*>(me->info)->RefCount==3);
}
static void prepareInit()
{
    sprintf(initText,"%d",id);
    storage[7]=99;
    actorSlots[3]=(void*)dataString;
    gameSlots[844]=(void*)pushable;
    Thing** v=reinterpret_cast<Thing**>(&script->Villagers);
    v[0]=villagers;
    v[1]=v[2]=villagers+6;
    memset(villagers,0,sizeof(villagers));
    memset(speaking,1,sizeof(speaking));
    initStep=0;
}
static void checkInit()
{
    check(initStep==3 && !strings && storage[7]==unsigned(id));
    for(int i=0;i<6;++i) {
        check(speaking[i]==(i!=id));
        check(villagers[i].data==(i==id?me->data:0));
        check(villagers[i].info==(i==id?me->info:0));
    }
}

namespace NScript {
struct FireHeartInitFixture {
    static void init(Entity* e){ e->Entity::Init(); }
};
}
static void __fastcall unexpected(void*) { abort(); }
int main()
{
    { CBaseClass base; CCharString s="1"; initStep=1; strcpy(initText,"1"); check(GFCharStringToInt(s)==1); }
    unsigned long state[sizeof(Entity)/4]={0};
    storage=state;
    storage[1]=reinterpret_cast<unsigned long>(&game);
    storage[5]=reinterpret_cast<unsigned long>(script);
    me=reinterpret_cast<Thing*>(&state[2]);
    me->table=actorSlots;
    bool** list=reinterpret_cast<bool**>(&script->ShouldVillagerSpeak);
    list[0]=speaking;
    list[1]=list[2]=speaking+6;
    int count=0;
    for(int pass=0;pass<512;++pass)for(id=0;id<6;++id) {
        int payload=pass*6+id;
        CCPPointerInfo info(1,unexpected,&payload);
        me->info=(pass&1)?&info:0;
        me->data=(pass&1)?&payload:0;
        prepareInit();
        NScript::FireHeartInitFixture::init(reinterpret_cast<Entity*>(state));
        checkInit();
        check(info.RefCount==((pass&1)?2:1));
        ++count;
    }
    printf("00d374a0_TEST PASS %d villager index, count and pushability cases\n",count);
    return 0;
}
