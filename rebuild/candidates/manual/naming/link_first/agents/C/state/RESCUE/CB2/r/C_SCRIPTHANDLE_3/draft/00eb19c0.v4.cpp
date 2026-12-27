// NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff::DoSayingWellDoneToHero() -- the pleased sheriff: talked to by the hero -> paused movie sequence, the "pleased" line (first time,
//   then HasSaidWellDoneToHero) or that line numbered 1..2 (NextLine); hit by the hero (or a special ability other than 14) ->
//   wait for the enflame reaction, "pleased, attacked" line, SheriffState 2
// Leaf: ?DoSayingWellDoneToHero@CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Identity (naming wave 11): ?DoSayingWellDoneToHero@CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@AAEXXZ (Ego_r.pdb / FableWin.pdb name lists); Ego_r.pdb / FableWin.pdb member order (DoGivingRewardToHero 0x00EB15C0 < DoSayingWellDoneToHero < AttackHero 0x00EB1EC0); this body says TEXT_QST_B07_SHERIFF_PLEASED; invented DoSuspicious
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB19C0, 1274 bytes (`ret`).
// Label: the catalog repeats DoBecomingSuspiciousOfHero for this second handler; the landed CMurderTwistSheriff::Main 0x00EAEF30
//   binds 0x00EB19C0 as DoSuspicious, so that name is kept (one symbol per address); by its strings and flag the original is
//   probably DoSayingWellDoneToHero.
// Twin: the landed CMurderTwistSheriff::DoRemindingHeroToKillSheriff 0x00EB15C0 (same model); 0x00EB10C0 and 0x00EB19C0 differ
//   only in the flag (+0x36 HasExpressedSuspicionToHero / +0x37 HasSaidWellDoneToHero) and the three line strings.
// Callees: as 0x00EB15C0, plus GFIntToCharString 0x0099F830, operator+(const char*, const CCharString&) 0x0099F690,
//   CCharString::operator const char* 0x0099E4C0.
// Data: "SCRIPT_NAME_HERO" 0x0125D1C8, "" 0x0122D70E, "TEXT_QST_B07_SHERIFF_PLEASED", "TEXT_QST_B07_SHERIFF_PLEASED_ATTACKED".
// Layout: PDB CMurderTwistSheriff: ParentClass +0x14, MyEntityHandle +0x1c, NextLine +0x30, flags +0x34..+0x37.
// Shape: talk block: first time the single line and the flag set, afterwards a cycling line (NextLine 1..2); the cycling
//   text lives in an inner block inside its arm, left by goto on the terminate exits (text destructor before the unpause).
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
void NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff::DoSayingWellDoneToHero()
{
    TRetVoid _Fail_Val;
    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptGameResourceObjectMovieBase speech_movie;
        Game->StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        if (HasSaidWellDoneToHero) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (NextLine > 2) NextLine = 1;
            CCharString text = "TEXT_QST_B07_SHERIFF_PLEASED" + GFIntToCharString(NextLine);
            if (Game->GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
                MyEntityHandle.Speak(Game->GetHero(), text, GROUP_SELECT_NONE, false, true, false);
                while (MyEntityHandle.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            NextLine++;
        } else {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (Game->GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
                MyEntityHandle.Speak(Game->GetHero(), "TEXT_QST_B07_SHERIFF_PLEASED", GROUP_SELECT_NONE, false, true, false);
                while (MyEntityHandle.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            HasSaidWellDoneToHero = true;
        }
    }
    if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        ParentClass->WaitForEnflameReactionIfNecessary(Me);
        CScriptGameResourceObjectMovieBase speech_movie;
        Game->StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        if (Game->GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
            MyEntityHandle.Speak(Game->GetHero(), "TEXT_QST_B07_SHERIFF_PLEASED_ATTACKED", GROUP_SELECT_NONE, false, true, false);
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
