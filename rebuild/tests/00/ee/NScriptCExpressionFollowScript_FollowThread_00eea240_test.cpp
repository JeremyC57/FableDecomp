#define FABLE_TEST_LINK_SUBJECT
#include <new>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CExpression_FollowScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/EScriptAIPriority.h"
#include "engine/TRetVoid.h"


namespace {
typedef NScript::CExpression_FollowScript Script;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
struct Instance { void** methods; };
void* interfaceSlots[656];
Instance game={interfaceSlots};
void* thingSlots[76];
Instance thing={thingSlots};
union ScriptImage { double align; unsigned char data[sizeof(Script)]; } script;
union HeroImage { double align; unsigned char data[sizeof(CScriptThing)]; } hero;
struct Value { void* vptr; void* data; CCPPointerInfo* info; };
unsigned stop, checks, frames, activity, starts, follows, names, removals, releases, handles, things, strings;
unsigned state;
bool success;
const Handle* started;
CScriptThing* target;
CCharString* quest;
unsigned char threadData[64];
void signal(unsigned n) { threadData[5]=(stop==n); }
void FABLE_FASTCALL release(void* data)
{
    assert(data==&thing || data==started);
    ++releases;
}
CCPPointerInfo* counter(void* item)
{
    return new CCPPointerInfo(1,release,item);
}
CScriptThing* FABLE_FASTCALL getTarget(Instance* self,void*,CScriptThing* result)
{
    assert(self==&game && !target);
    target=result;
    Value* v=reinterpret_cast<Value*>(result);
    new (result) CScriptThing;
    v->data=state?&thing:0;
    v->info=state?counter(&thing):0;
    return result;
}
bool FABLE_FASTCALL alive(Instance* self,void*)
{
    assert(self==&thing && !activity++);
    return state==2;
}
bool FABLE_FASTCALL start(Instance* self,void*,const CScriptThing& actor,Handle& output,EScriptAIPriority priority)
{
    assert(self==&game && &actor==target && !starts++ && priority==SCRIPT_AI_PRIORITY_HIGHEST);
    started=&output;
    Value* v=reinterpret_cast<Value*>(reinterpret_cast<unsigned char*>(&output)+4);
    assert(!v->data && !v->info);
    if (success) { v->data=&output; v->info=counter(&output); }
    return success;
}
CScriptThing& FABLE_FASTCALL getHero(Instance* self,void*)
{
    assert(self==&game && starts==1 && !follows);
    return *reinterpret_cast<CScriptThing*>(hero.data);
}
void FABLE_FASTCALL advance(Instance* self,void*)
{
    assert(self==&game && follows==1 && frames<stop);
    signal(++frames+2);
}
CCharString* FABLE_FASTCALL getName(Instance* self,void*,CCharString* result)
{
    assert(self==&game && !names++ && !starts);
    quest=result;
    new (quest) CCharString;
    return result;
}
void FABLE_FASTCALL deactivate(Instance* self,void*,const CCharString& name,unsigned long delay)
{
    assert(self==&game && &name==quest && !delay && !removals++);
}
}
inline CBaseClass::CBaseClass() {}
inline CScriptThing::CScriptThing() {}
inline CScriptThing::CScriptThing(const CScriptThing& source) : CBaseClass(source), PImp(source.PImp) {}
inline CBaseClass::~CBaseClass() { if (this==target) ++things; }
inline CCharString::CCharString() : PStringData(0) {}
inline CCharString::~CCharString() { assert(this==quest); ++strings; }
inline CBaseObject::CBaseObject() : IntelligentPointer(0) {}
inline CBaseObject::~CBaseObject() { ++handles; }
inline void CBaseObject::Validate() const { abort(); }
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating()
{
    assert(static_cast<void*>(this)==script.data);
    return ++checks==stop;
}
#endif
inline void Handle::FollowThing(const CScriptThing& actor,float distance,bool run)
{
    assert(this==started && static_cast<const void*>(&actor)==hero.data && distance==1.0f && run);
    ++follows;
    signal(2);
}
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
inline void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing&, unsigned long, ETextGroupSelectionMethod, bool, bool, bool) { abort(); }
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
inline bool CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask() const { abort(); }
inline bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Wait(float) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Validate() const { abort(); }

int main()
{
    interfaceSlots[71]=(void*)getTarget;
    interfaceSlots[8]=(void*)start;
    interfaceSlots[70]=(void*)getHero;
    interfaceSlots[7]=(void*)advance;
    interfaceSlots[655]=(void*)getName;
    interfaceSlots[281]=(void*)deactivate;
    thingSlots[75]=(void*)alive;
    Script* owner=reinterpret_cast<Script*>(script.data);
    *reinterpret_cast<void**>(script.data+0x40)=&game;
    *reinterpret_cast<void**>(script.data+0x2c)=threadData;
#ifndef FABLE_TEST_WITH_THREAD_OWNER
    assert(!owner->IsActiveThreadTerminating());
#endif
    {
        Handle handle;
        CScriptThing emptyThing;
        CScriptThing copy(emptyThing);
        assert(copy.PImp.IsNull());
        assert(handle.PImp.IsNull());
        CCharString empty;
        quest=&empty;
    }
    assert(handles==1 && strings==1);
    unsigned cases=0;
    for (state=0;state<3;++state)
    for (unsigned startOK=0;startOK<2;++startOK)
    for (stop=1;stop<=1024;++stop) {
        success=startOK!=0;
        checks=frames=activity=starts=follows=names=removals=releases=handles=things=strings=0;
        target=0; started=0; quest=0;
        signal(1);
        owner->FollowThread();
        unsigned scripted=state==2 && stop!=1;
        unsigned ended=state!=2 && stop!=1;
        assert(target && activity==(state!=0) && starts==scripted && follows==scripted);
        assert(frames==(scripted?stop-2:0) && handles==scripted && things==1);
        assert(names==ended && removals==ended && strings==ended);
        assert(releases==(state!=0)+(scripted && success));
#ifndef FABLE_TEST_WITH_THREAD_OWNER
        assert(checks==(scripted?stop:1));
#endif
        ++cases;
    }
    printf("00eea240_TEST PASS (%u follow and cancellation cases)\n",cases);
    return 0;
}
