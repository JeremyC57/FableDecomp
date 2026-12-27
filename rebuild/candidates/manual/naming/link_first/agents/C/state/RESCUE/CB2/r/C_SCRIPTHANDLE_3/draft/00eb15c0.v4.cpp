// NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff::DoGivingRewardToHero() -- the sheriff's reaction once the assassin is dead: talked to by the hero
//   -> paused movie sequence, "assassin killed" line while alive, 1000 gold, SheriffState 3; hit by the hero (or by any of his
//   special abilities except ability 14) -> wait for the enflame reaction, paused "hero sussed" line, SheriffState 2
// Leaf: ?DoGivingRewardToHero@CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Identity (naming wave 11): ?DoGivingRewardToHero@CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@AAEXXZ (Ego_r.pdb / FableWin.pdb name lists); Ego_r.pdb / FableWin.pdb member order (DoBecomingSuspiciousOfHero 0x00EB10C0 < DoGivingRewardToHero < DoSayingWellDoneToHero 0x00EB19C0 < AttackHero 0x00EB1EC0); this body says TEXT_QST_B07_SHERIFF_ASSASSIN_KILLED (the hero killed the assassin: the reward); invented DoRemindingHeroToKillSheriff
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB15C0, 1010 bytes (`ret`).
// Label: the catalog files 0x00EB15C0 under CMurderTwistAssassin, but the landed CMurderTwistSheriff::Main 0x00EAEF30 calls it
//   on the sheriff and it writes the parent quest's SheriffState (+0x48); the original method name is not in any PDB dump.
// Callees: CScriptThing slots 21 MsgIsHitBy / 27 MsgIsTalkedToBy / 41 MsgIsHitBySpecialAbilityFrom / 42
//   MsgIsHitByAnySpecialAbilityFrom (vtable 0x01238C8C), scripted-thing handle slots 12 GetScriptThing / 13 Speak / 26
//   IsPerformingScriptTask (vtable 0x0127094C), ~CScriptThing 0x004AA840, GameCalls slots 7 NewScriptFrame, 70 GetHero, 126
//   GiveHeroGold, 264 GetHealth, 370 StartMovieSequence, 379 PauseAllNonScriptedEntities, IsActiveThreadTerminating 0x00F35B30,
//   CV_MurderTwistFinalScript::WaitForEnflameReactionIfNecessary 0x00EB0700, CBaseObject 0x0099A380 / ~ 0x0099A430, movie PImp
//   dtor 0x006E7AB0, movie dtor 0x006E7B80, CCharString 0x0099EBF0 / ~ 0x0099EAE0.
// Data: "SCRIPT_NAME_HERO" 0x0125D1C8, "" 0x0122D70E, "TEXT_QST_B07_SHERIFF_ASSASSIN_KILLED" 0x012EFE78,
//   "TEXT_QST_B07_SHERIFF_ASSASSIN_KILLED_HERO_SUSSED" 0x012EFE44.
// Shape: the movie object is the landed CMeetSisterMessenger::Main 0x00E292C0 destructor-less view: retail expands its
//   destructor at the first block's in-loop exit and both normal ends and calls the out-of-line copy elsewhere.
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
void NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff::DoGivingRewardToHero()
{
    TRetVoid _Fail_Val;
    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptGameResourceObjectMovieBase speech_movie;
        Game->StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        if (Game->GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
            MyEntityHandle.Speak(Game->GetHero(), "TEXT_QST_B07_SHERIFF_ASSASSIN_KILLED", GROUP_SELECT_NONE, false, true, false);
            while (MyEntityHandle.IsPerformingScriptTask()) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        Game->GiveHeroGold(1000);
        ParentClass->SheriffState = SHERIFF_STATE_3;
    }
    if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        ParentClass->WaitForEnflameReactionIfNecessary(Me);
        CScriptGameResourceObjectMovieBase speech_movie;
        Game->StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        if (Game->GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
            MyEntityHandle.Speak(Game->GetHero(), "TEXT_QST_B07_SHERIFF_ASSASSIN_KILLED_HERO_SUSSED", GROUP_SELECT_NONE, false, true, false);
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
