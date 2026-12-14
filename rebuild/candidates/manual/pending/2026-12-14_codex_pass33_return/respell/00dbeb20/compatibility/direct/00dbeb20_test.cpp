#define FABLE_TEST_LINK_SUBJECT
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#ifdef FABLE_TEST_WITH_MOVIE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#endif
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/EMusicSetType.h"
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_NewOakValeIntroScript.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_distance.h"
#include "engine/CWideScreenMagicPauseEntities.h"
void FABLE_FASTCALL AddLogbookStoryEntry(long entry);

typedef NScript::CQ_NewOakValeIntroScript Quest;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
typedef std::map<CCharString, Handle> Cast;
struct Thing { void** table; void* data; void* info; };
static unsigned long storage[sizeof(Quest)/4];
static Quest* script=reinterpret_cast<Quest*>(storage);
static void* gameSlots[920];
static void* game=gameSlots;
static void* actorSlots[79];
static Thing hero;
static int ready, nearDad, stop, polls, checks, distanceCalls, frames, step, strings, ctors, drops;
static int actorRefs, movieRefs, castEntries, moviePayload, actorPayload;
static Handle* actor;
static Handle* castTarget;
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
inline CBaseObject::CBaseObject():IntelligentPointer(0){++ctors;}
inline CBaseObject::~CBaseObject(){++drops;}
inline void CBaseObject::Validate() const {abort();}
inline bool CScriptBase::IsActiveThreadTerminating() {check((void*)this==storage);return ++polls==stop;}
inline bool CScriptThing::IsAlive()const{abort();}
inline void Handle::FollowThing(const CScriptThing&,float,bool){abort();}
inline void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool){abort();}
inline bool Handle::IsPerformingScriptTask()const{abort();}
inline Handle::CScriptGameResourceObjectScriptedThingBase(){}
inline Handle::~CScriptGameResourceObjectScriptedThingBase(){}
inline Handle& Handle::operator=(const Handle& h) {PImp=h.PImp;return *this;}
template<class T> struct ServiceTable:T {virtual ~ServiceTable() {}};
template struct ServiceTable<CScriptThing>;
namespace std {
template<> inline Handle& Cast::operator[](const CCharString& text)
{
    check(step==11 && same(text,"HERO") && !castEntries++);
    return *castTarget;
}
}
static void __fastcall frame(void* g,void*) {check(g==&game);++frames;}
static Thing* __fastcall getHero(void* g,void*){check(g==&game);return &hero;}
static Thing* __fastcall lookup(void* g,void*,Thing* out,const CCharString& text)
{
    check(g==&game);out->table=actorSlots;out->info=0;out->data=0;
    if(step==0 || step==1) check(same(text,"M_PostAttackStart"));
    else if(step==2 || step==18) check(same(text,"V_OakVale"));
    else check(step==10 && same(text,"MK_OVI_DADTRIGGER"));
    return out;
}
static bool __fastcall alive(void*,void*){check(!step);return ++checks>ready;}
static void __fastcall music(void* g,void*,int value)
{
    check(g==&game && ((step==0 && value==45) || (step==8 && value==57))); ++step;
}
static void __fastcall teleport(void* g,void*,const Thing* target,const Thing* marker,bool extra)
{
    check(g==&game && step++==1 && target==&hero && marker->table==actorSlots && !extra);
}
static void __fastcall limbo(void* g,void*,const Thing* village,bool enabled)
{
    check(g==&game && village->table==actorSlots && step++==(enabled?2:18));
}
static void __fastcall money(void* g,void*,bool visible){check(g==&game && !visible && step++==3);}
static void __fastcall take(void* g,void*,const CCharString& key)
{
    check(g==&game && step++==4 && same(key,"OBJECT_TEDDY_BEAR_UNGIVEABLE"));
}
inline void FABLE_FASTCALL AddLogbookStoryEntry(long entry){check(entry==20 && step++==5);}
static void __fastcall reset(void* g,void*,float dt){check(g==&game && dt==0 && step++==6);}
static void __fastcall defaultView(void* g,void*){check(g==&game && step++==7);}
static void __fastcall fade(void* g,void*){check(g==&game && step++==9);}
inline bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a,const CScriptThing& b,float limit)
{
    check((const void*)&a==&hero && (const void*)&b!=&hero && limit==5.0f && step==10);
    return ++distanceCalls>nearDad;
}
static void __fastcall dropActor(void* p){check(p==&actorPayload && step==23);++actorRefs;}
static void __fastcall dropMovie(void* p){check(p==&moviePayload && step++==17);++movieRefs;}
static void install(void* p,void* payload,void (__fastcall* release)(void*))
{
    void** h=static_cast<void**>(p);
    check(!h[2] && !h[3]);
    CCPPointerInfo* count=new CCPPointerInfo(1,release,payload);
    h[2]=payload;h[3]=count;
}
static bool __fastcall begin(void* g,void*,Thing* t,Handle* handle,int priority)
{
    check(g==&game && t==&hero && priority==4 && step++==10 && script->DadFound);
    actor=handle;install(handle,&actorPayload,dropActor);return true;
}
static void __fastcall movie(void* g,void*,const CCharString& label,Movie* h)
{
    check(g==&game && same(label,"") && step++==11 && castEntries==1);
    check(actor->PImp.Info && actor->PImp.Info->RefCount==2);
    install(h,&moviePayload,dropMovie);
}
static void __fastcall pauseAll(void* g,void*,bool pause){check(g==&game && step++==(pause?12:16));}
static void __fastcall camera(void* g,void*,bool fix){check(g==&game && step++==(fix?13:15));}
inline void FABLE_FASTCALL RunCutsceneMacro(const CCharString& label,Cast&,std::map<CCharString,bool>* flags,
    std::map<CCharString,CCharString>* args,bool skip,bool load)
{
    check(step++==14 && same(label,"CS_OAKVALEINTRO_HESDEADJIM") && !flags && !args && !skip && load);
}
static void __fastcall clockOn(void* g,void*,bool stopped,long& token)
{
    check(g==&game && !stopped && step++==19 && &token==&script->StopTimeIndex && token==74);
    check(movieRefs==1 && castTarget->PImp.Info->RefCount==1);
}
static void __fastcall deactivate(void* g,void*,const CCharString& text,unsigned long arg)
{
    check(g==&game && step++==20 && !arg && same(text,"Q__OakValeIntro_PostAttack"));
}
static void __fastcall theme(void* g,void*,float t){check(g==&game && !t && step++==21);}
static void __fastcall musicOff(void* g,void*,bool fadeOut){check(g==&game && !fadeOut && step++==22);}
template<class T> static void require(T addr){check(addr!=0);}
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

inline void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector&, float, EScriptEntityMoveType, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing&, float, EScriptEntityMoveType, bool, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing&, EScriptEntityMoveType, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing&) { abort(); }
inline bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing&) const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::ClearCommands() { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() { abort(); }
inline CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing&, const char*, ETextGroupSelectionMethod, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion(const CScriptThing&, const char*, const CCharString&, const CCharString&,
                                 const CCharString&, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Converse(const CScriptGameResourceObjectScriptedThingBase&, const char*) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::PerformExpression(const CScriptThing&, const CCharString&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::PlayAnimation(const CCharString&, bool, bool, bool, bool, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(const CCharString&, bool, bool, bool, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation(const CCharString&, long, bool, bool, bool, bool, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::ClearAllActions() { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::ClearAllActionsIncludingLoopingAnimations() { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(CScriptThing&, EScriptEntityMoveType, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::DropGenericBox() { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons() { abort(); }
inline bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Wait(float) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Validate() const { abort(); }



int main()
{
    require(&CScriptBase::IsActiveThreadTerminating);
    require(&RunCutsceneMacro);require(&AddLogbookStoryEntry);require(&IsDistanceBetweenThingsUnder);
    require(&Cast::operator[]);require(&Handle::operator=);
    {CCharString text("HERO");Cast empty;check(empty.size()==0 && same(text,"HERO"));}
#ifndef FABLE_TEST_WITH_MOVIE
    {Movie empty;}
#endif
    gameSlots[7]=(void*)frame;gameSlots[8]=(void*)begin;gameSlots[70]=(void*)getHero;gameSlots[72]=(void*)lookup;
    gameSlots[125]=(void*)take;gameSlots[280]=(void*)deactivate;gameSlots[341]=(void*)money;
    gameSlots[370]=(void*)movie;gameSlots[371]=(void*)camera;gameSlots[374]=(void*)fade;gameSlots[379]=(void*)pauseAll;
    gameSlots[416]=(void*)defaultView;gameSlots[417]=(void*)reset;gameSlots[440]=(void*)limbo;gameSlots[472]=(void*)teleport;
    gameSlots[648]=(void*)clockOn;gameSlots[657]=(void*)theme;gameSlots[697]=(void*)musicOff;gameSlots[698]=(void*)music;
    actorSlots[75]=(void*)alive;
    int cases=0;
    for(ready=0;ready<8;++ready)for(nearDad=0;nearDad<8;++nearDad)for(stop=0;stop<20;++stop){
        memset(storage,0,sizeof(storage)); storage[16]=reinterpret_cast<unsigned long>(&game);
        script->StopTimeIndex=74;
        polls=checks=distanceCalls=frames=step=strings=ctors=drops=actorRefs=movieRefs=castEntries=0;
        bool done=stop==0 || stop>ready+nearDad+3;
        {
            Handle target;castTarget=&target;
            script->PostAttackStuff();
            check(polls==(done?ready+nearDad+3:stop) && strings==0);
            check(step==(done?23:stop<=ready+1?0:stop==ready+2?6:10));
            check(script->DadFound==done && movieRefs==int(done) && !actorRefs);
            check(checks==(!done && stop<=ready?stop:ready+1));
            int waited=done?nearDad:stop<=ready+2?0:stop-ready-2;
            if(waited>nearDad)waited=nearDad;
            check(frames==(!done && stop<=ready+1?checks-(stop==ready+1):ready+1+waited));
            check(castEntries==int(done));
        }
        check(actorRefs==int(done) && ctors==drops);++cases;
    }
    printf("00dbeb20_TEST PASS %d restart, camera, movie and cleanup cases\n",cases);
    return 0;
}
