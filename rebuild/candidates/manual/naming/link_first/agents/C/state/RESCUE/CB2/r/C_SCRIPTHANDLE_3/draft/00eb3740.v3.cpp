// NScript::CV_MurderTwistFinalScript::CMurderTwistSheriffGuard::DoSayingThankYouToHero() -- a sheriff's guard after the assassin is dealt with: talked to by the hero
//   -> paused movie sequence, a cycling per-guard "grateful" line ("..._SHERIFF" + Name + NextLine 1..2) while alive, NextLine
//   advanced; hit by the hero (or by a special ability other than 14) without having been enflamed -> paused "attacked" line,
//   SheriffState 2
// Leaf: ?DoSayingThankYouToHero@CMurderTwistSheriffGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Naming wave 35c: Ego_r.pdb + FableWin.pdb ?DoSayingThankYouToHero@CMurderTwistSheriffGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ (private, non-virtual: AAE) -- the entity class is nested in
//   NScript::CV_MurderTwistFinalScript (engine/CV_MurderTwistFinalScript.h declares it so); was a global `struct CMurderTwistSheriffGuard`
//   (?DoSayingThankYouToHero@CMurderTwistSheriffGuard@@QAEXXZ). The layouts and the body are unchanged (the shared header's model is not adopted here: see NOTES).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB3740, 1108 bytes (`ret`).
// Twin: CMurderTwistAssassin::DoRemindingHeroToKillSheriff 0x00EB4F80 (this chunk) and the landed CMurderTwistSheriff
//   ::DoRemindingHeroToKillSheriff 0x00EB15C0; same model.
// Callees: as 0x00EB4F80, plus operator+(const CCharString&, const CCharString&) 0x0099F570 and
//   CV_MurderTwistFinalScript::HasHeroEnflamedEntity 0x00EB07D0.
// Data: "SCRIPT_NAME_HERO" 0x0125D1C8, "" 0x0122D70E, "TEXT_QST_B07_GUARD_GRATEFUL_SHERIFF" 0x012F0098,
//   "TEXT_QST_B07_GUARD_GRATEFUL_SHERIFF_ATTACKED" 0x012F0068.
// Layout: PDB CMurderTwistSheriffGuard: ParentClass +0x14, MyEntityHandle +0x1c, NextLine +0x2c, ID +0x30, Name +0x34.
// Shape: as 0x00EB4F80: the line text lives in an inner block opened right after the movie declaration and left by goto on
//   the terminate exits; the hit test ANDs !HasHeroEnflamedEntity onto the landed hit condition.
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

#pragma inline_depth(1)
void NScript::CV_MurderTwistFinalScript::CMurderTwistSheriffGuard::DoSayingThankYouToHero()
{
    TRetVoid _Fail_Val;
    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptGameResourceObjectMovieBase speech_movie;
        Game->StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        if (NextLine > 2) NextLine = 1;
        CCharString text = "TEXT_QST_B07_GUARD_GRATEFUL_SHERIFF" + Name + GFIntToCharString(NextLine);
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
        if (Game->GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
            MyEntityHandle.Speak(Game->GetHero(), "TEXT_QST_B07_GUARD_GRATEFUL_SHERIFF_ATTACKED" + Name, GROUP_SELECT_NONE, false, true, false);
            while (MyEntityHandle.IsPerformingScriptTask()) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        ParentClass->SheriffState = SHERIFF_STATE_2;
    }
}
#pragma inline_depth()
