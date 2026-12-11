#ifdef FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>

struct RefCount { long users; void* release; void* item; };
struct ScriptValue { void* vtable; void* implementation; RefCount* count; };
struct Dispatch { void** vtable; };
static Dispatch game, trader;
static void* gameTable[0x548/4+1];
static void* traderTable[0x12c/4+1];
static unsigned char script[0x80];
static unsigned int stopCheck, killFrame, deadFrame, frame;
static unsigned int checks, killedChecks, aliveChecks, strings, destroyedStrings, removed, released, baseDestroyed;
static int healthBar;
static bool wasKilled;

template<class T> static T& at(void* base,unsigned int offset) {
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(base)+offset);
}
extern "C" void __fastcall RunWatch(void*,void*,ScriptValue);
extern "C" void __cdecl UnexpectedTraderCall() { std::abort(); }
extern "C" bool __fastcall IsTerminating(void* self,void*) {
    assert(self==script); return ++checks==stopCheck;
}
extern "C" void* __fastcall MakeString(void* self,void*,const char* literal,long length) {
    assert(literal && literal[0]==0 && length==-1); ++strings;
    at<const char*>(self,0)=literal; return self;
}
extern "C" void __fastcall DestroyString(void* self,void*) {
    assert(at<const char*>(self,0)[0]==0); ++destroyedStrings;
}
extern "C" bool __fastcall Killed(Dispatch* self,void*,const char** attacker) {
    assert(self==&trader && attacker && **attacker==0); ++killedChecks; return frame==killFrame;
}
extern "C" bool __fastcall Alive(Dispatch* self,void*) {
    assert(self==&trader); ++aliveChecks; return frame<deadFrame;
}
extern "C" void __fastcall Next(Dispatch* self,void*) { assert(self==&game); ++frame; }
extern "C" void __fastcall Remove(Dispatch* self,void*,int id) {
    assert(self==&game && id==healthBar); ++removed;
}
extern "C" void __fastcall Release(Dispatch* self,void*) { assert(self==&trader); ++released; }
extern "C" void __fastcall BaseDtor(ScriptValue* self,void*) {
    assert(!self->implementation && !self->count); ++baseDestroyed;
}
static void exercise(bool hasImplementation, unsigned int references) {
    unsigned int f=0,t=0,kq=0,aq=0,attempts=0;
    wasKilled=false;
    for(;;) {
        if(++t==stopCheck) break;
        ++attempts;
        if(hasImplementation) ++kq;
        if(hasImplementation && f==killFrame) {
            if(++t==stopCheck) break;
            if(++t==stopCheck) break;
            wasKilled=true;
            break;
        }
        if(hasImplementation) ++aq;
        if(!hasImplementation || f>=deadFrame) { ++t; break; }
        ++f;
    }
    frame=checks=killedChecks=aliveChecks=strings=destroyedStrings=removed=released=baseDestroyed=0;
    std::memset(script,0,sizeof(script));
    at<void*>(script,0x40)=&game;
    at<int>(script,0x68)=healthBar;
    ScriptValue value={0,hasImplementation?&trader:0,0};
    if(references) {
        value.count=new RefCount;
        value.count->users=references;
        value.count->release=reinterpret_cast<void*>(&Release);
        value.count->item=&trader;
    }
    RunWatch(script,0,value);
    assert(frame==f && checks==t && killedChecks==kq && aliveChecks==aq);
    assert(strings==attempts && destroyedStrings==attempts && baseDestroyed==1);
    assert(removed==unsigned(wasKilled) && (at<unsigned char>(script,0x4e)!=0)==wasKilled);
    assert(released==unsigned(references==1));
    if(references>1) { assert(value.count->users==long(references-1)); delete value.count; }
}
int main() {
    game.vtable=gameTable; trader.vtable=traderTable;
    gameTable[0x1c/4]=reinterpret_cast<void*>(&Next);
    gameTable[0x548/4]=reinterpret_cast<void*>(&Remove);
    traderTable[0x48/4]=reinterpret_cast<void*>(&Killed);
    traderTable[0x12c/4]=reinterpret_cast<void*>(&Alive);
    unsigned long cases=0;
    for(stopCheck=0;stopCheck<=7;++stopCheck)
    for(killFrame=0;killFrame<=4;++killFrame)
    for(deadFrame=0;deadFrame<=4;++deadFrame)
    for(unsigned int has=0;has<=1;++has)
    for(unsigned int refs=0;refs<=3;++refs) {
        healthBar=int(cases)*31-1744;
        exercise(has!=0,refs);
        ++cases;
    }
    std::printf("%lu optimized object cases\n00e200b0_TEST PASS\n",cases);
}

// Unreached CScriptThing vtable entries stop the test if called.
#pragma comment(linker,"/alternatename:@RunWatch@20=?WatchForTraderDead@CQR_EscortTraderScript@NScript@@QAEXVCScriptThing@@@Z")
#pragma comment(linker,"/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_UnexpectedTraderCall")
#pragma comment(linker,"/alternatename:??1CBaseClass@@UAE@XZ=@BaseDtor@8")
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=@DestroyString@8")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker,"/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@IsTerminating@8")
#else
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "engine/TRetVoid.h"

static void check(bool value) { if (!value) std::exit(1); }
struct Scenario {
    unsigned int stop, killed, alive, frame, checks, killQueries, aliveQueries, removed, destroyed;
    bool hasImplementation;
};
struct CScriptThing {
    Scenario* scenario;
    ~CScriptThing() { ++scenario->destroyed; }
    bool MsgIsKilledBy(const char* killer) const {
        check(std::strcmp(killer, "") == 0);
        ++scenario->killQueries;
        return scenario->hasImplementation && scenario->frame == scenario->killed;
    }
    bool IsAlive() const {
        ++scenario->aliveQueries;
        return scenario->hasImplementation && scenario->frame < scenario->alive;
    }
};
struct GameInterface {
    Scenario* scenario;
    void NewScriptFrame() { check(scenario->frame < 8); ++scenario->frame; }
    void RemoveQuestInfoElement(long id) { check(id == 731); ++scenario->removed; }
};
namespace NScript {
struct CQR_EscortTraderScript {
    GameInterface* Game;
    long TraderHealthBarID;
    bool TraderKilled;
    bool IsActiveThreadTerminating() {
        ++Game->scenario->checks;
        return Game->scenario->checks == Game->scenario->stop;
    }
    void WatchForTraderDead(CScriptThing trader);
};
}
void NScript::CQR_EscortTraderScript::WatchForTraderDead(CScriptThing trader)
{
    TRetVoid _Fail_Val;
    if (false) {} else for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        if (trader.MsgIsKilledBy("")) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            break;
        } else if (!trader.IsAlive()) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            return;
        }
    }
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    Game->RemoveQuestInfoElement(TraderHealthBarID);
    TraderKilled = true;
}

static void run(unsigned int stop, unsigned int kill, unsigned int alive, bool impl,
                unsigned int frames, unsigned int checks, unsigned int killQueries,
                unsigned int aliveQueries, bool removed) {
    Scenario scenario = {stop,kill,alive,0,0,0,0,0,0,impl};
    GameInterface game = {&scenario};
    NScript::CQR_EscortTraderScript script = {&game,731,false};
    {
        CScriptThing trader = {&scenario};
        script.WatchForTraderDead(trader);
        check(scenario.destroyed == 1);
    }
    check(scenario.destroyed == 2 && scenario.frame == frames && scenario.checks == checks);
    check(scenario.killQueries == killQueries && scenario.aliveQueries == aliveQueries);
    check(scenario.removed == (removed ? 1U : 0U) && script.TraderKilled == removed);
}
int main() {
    run(1,0,8,true, 0,1,0,0,false);
    run(2,0,8,true, 0,2,1,0,false);
    run(3,0,8,true, 0,3,1,0,false);
    run(0,0,0,true, 0,3,1,0,true);
    run(0,2,8,true, 2,5,3,2,true);
    run(0,7,1,true, 1,3,2,2,false);
    run(2,7,8,true, 1,2,1,1,false);
    run(2,7,0,true, 0,2,1,1,false);
    run(0,0,8,false, 0,2,1,1,false);
    std::puts("00e200b0_TEST PASS");
    return 0;
}

#endif
