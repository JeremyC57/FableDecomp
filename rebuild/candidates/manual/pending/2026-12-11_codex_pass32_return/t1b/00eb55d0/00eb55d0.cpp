// Leaf: ?Main@CMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
// Inferred: the unread entry word and its store at 00EB55DF are the folded
// conditional-temporary flag. Removing it gives 362/370 and changes Me's register.
// The exact unexecuted expression is unknown. Both live trust arms, their exact
// call sites and the bool trusts_hero are independently visible in FableWin.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_MAIN_PASS32
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/CV_MurderTwistFinalScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/EScriptAIPriority.h"
#include "engine/TRetVoid.h"

void NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::Main()
{
    TRetVoid _Fail_Val;
    true ? (void)0 : (void)CIsThingAlive(Me);
    SetPredicate(CIsThingAlive(Me));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    if (MyEntityHandle.IsValid()) MyEntityHandle.Release();
    while (!Game.StartScriptingEntity(Me, MyEntityHandle, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    bool trusts_hero = ParentClass.DoesAssassinTrustHero();
    while (ParentClass.AssassinState == ASSASSIN_STATE_0 || ParentClass.AssassinState == ASSASSIN_STATE_1) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (trusts_hero) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            DoAskingHeroToTalkToAssassin();
        } else {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            DoAskingHeroToTalkToAssassin();
        }
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    while (ParentClass.AssassinState == ASSASSIN_STATE_3) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        DoSayingThankYouToHero();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    if (ParentClass.AssassinState == ASSASSIN_STATE_2) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        AttackHero();
    }
    while (true) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}
