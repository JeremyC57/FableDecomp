// NScript::CV_MurderTwistFinalScript::CMurderTwistSheriffGuard::DoAskingHeroToSpeakToBoss() -- a sheriff's guard sending the hero to the sheriff: talked to by the
//   hero -> paused movie sequence, a cycling greeting ("..._TASK_DECLINED" once the hero declined the task, else "..._GREETING",
//   + Name + NextLine 1..2) while alive; hit by the hero (or a special ability other than 14) without having been enflamed ->
//   paused cycling "attacked" line; NextLine advanced after each line
// Leaf: ?DoAskingHeroToSpeakToBoss@CMurderTwistSheriffGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Naming wave 35c: Ego_r.pdb + FableWin.pdb ?DoAskingHeroToSpeakToBoss@CMurderTwistSheriffGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ (private, non-virtual: AAE) -- the entity class is nested in
//   NScript::CV_MurderTwistFinalScript (engine/CV_MurderTwistFinalScript.h declares it so); was a global `struct CMurderTwistSheriffGuard`
//   (?DoAskingHeroToSpeakToBoss@CMurderTwistSheriffGuard@@QAEXXZ). The layouts and the body are unchanged (the shared header's model is not adopted here: see NOTES).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB23E0, 1298 bytes (`ret`).
// Twin: CMurderTwistSheriffGuard::DoSayingThankYouToHero 0x00EB3740 (this chunk); same model.
// Data: "TEXT_QST_B07_GUARD_TASK_DECLINED" 0x012EFF4C, "TEXT_QST_B07_GUARD_GREETING" 0x012EFF30,
//   "TEXT_QST_B07_GUARD_ATTACKED" 0x012EFF14.
// Layout: CV_MurderTwistFinalScript retail TaskDeclined +0x50 (PDB +0x64).
// Shape: the greeting prefix is a block-scope CCharString built from a literal ternary before the movie (destroyed last on every
//   exit); each line text lives in an inner block left by goto on the terminate exits.
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTBASE_FORCEINLINE_DTOR
#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CV_MurderTwistFinalScript.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_text.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/TRetVoid.h"

#pragma inline_depth(2)
void NScript::CV_MurderTwistFinalScript::CMurderTwistSheriffGuard::DoAskingHeroToSpeakToBoss()
{
    TRetVoid _Fail_Val;
    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CCharString text_name(ParentClass->TaskDeclined ? "TEXT_QST_B07_GUARD_TASK_DECLINED" : "TEXT_QST_B07_GUARD_GREETING");
        CScriptGameResourceObjectMovieBase speech_movie;
        Game->StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        if (NextLine > 2) NextLine = 1;
        CCharString text = text_name + Name + GFIntToCharString(NextLine);
        if (Game->GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
            MyEntityHandle.Speak(Game->GetHero(), text, GROUP_SELECT_NONE, false, true, false);
            while (MyEntityHandle.IsPerformingScriptTask()) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        NextLine++;
    }
    if ((Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")))
        && !ParentClass->HasHeroEnflamedEntity(Me)) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptGameResourceObjectMovieBase speech_movie;
        Game->StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        if (NextLine > 2) NextLine = 1;
        CCharString text = "TEXT_QST_B07_GUARD_ATTACKED" + Name + GFIntToCharString(NextLine);
        if (Game->GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
            MyEntityHandle.Speak(Game->GetHero(), text, GROUP_SELECT_NONE, false, true, false);
            while (MyEntityHandle.IsPerformingScriptTask()) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        NextLine++;
    }
}
#pragma inline_depth()
