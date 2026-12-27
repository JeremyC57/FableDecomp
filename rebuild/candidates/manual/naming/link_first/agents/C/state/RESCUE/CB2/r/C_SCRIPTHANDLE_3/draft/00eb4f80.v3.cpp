// NScript::CV_MurderTwistFinalScript::CMurderTwistAssassin::DoRemindingHeroToKillSheriff() -- the assassin waiting for the hero to kill the sheriff: talked to by the hero
//   -> paused movie sequence, a cycling "task incomplete" line (NextLine 1..2) while alive, NextLine advanced; hit by the hero (or
//   by any of his special abilities except ability 14) -> wait for the enflame reaction, paused "double crossed" line, AssassinState 2
// Leaf: ?DoRemindingHeroToKillSheriff@CMurderTwistAssassin@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Naming wave 35c: Ego_r.pdb + FableWin.pdb ?DoRemindingHeroToKillSheriff@CMurderTwistAssassin@CV_MurderTwistFinalScript@NScript@@AAEXXZ (private, non-virtual: AAE) -- the entity class is nested in
//   NScript::CV_MurderTwistFinalScript (engine/CV_MurderTwistFinalScript.h declares it so); was a global `struct CMurderTwistAssassin`
//   (?DoRemindingHeroToKillSheriff@CMurderTwistAssassin@@QAEXXZ). The layouts and the body are unchanged (the shared header's model is not adopted here: see NOTES).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB4F80, 1044 bytes (`ret`).
// Twin: the landed CMurderTwistSheriff::DoRemindingHeroToKillSheriff 0x00EB15C0 (same callees, same movie/destroy shape); its
//   model is reused verbatim (all shared callees bind to the same retail addresses).
// Callees: as 0x00EB15C0, plus GFIntToCharString 0x0099F830 and operator+(const char*, const CCharString&) 0x0099F690 (both
//   __fastcall with the hidden result in ecx), CCharString::operator const char* 0x0099E4C0.
// Data: "SCRIPT_NAME_HERO" 0x0125D1C8, "" 0x0122D70E, "TEXT_QST_B07_ASSASSIN_TASK_INCOMPLETE" 0x012F0344,
//   "TEXT_QST_B07_ASSASSIN_DOUBLE_CROSSED" 0x012F031C.
// Layout: PDB CMurderTwistAssassin: ParentClass +0x14, MyEntityHandle +0x1c, NextLine +0x2c; CV_MurderTwistFinalScript retail
//   AssassinState +0x4c (PDB +0x60, the whole PDB view sits 0x14 higher).
// Shape: the talk block's line text lives in an inner block that opens right after the movie declaration (so its lexical
//   scope covers the "" movie-name temporary, which therefore takes the next string slot) and closes after NextLine++; the
//   two terminate exits leave that block by goto to full exit copies (text destructor first, then the unpause and the
//   movie destroy, as retail; the in-loop copy cross-jumps into block 2's tail).
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTBASE_FORCEINLINE_DTOR
#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_ASSASSIN
#include "engine/CV_MurderTwistFinalScript.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_text.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/TRetVoid.h"

#pragma inline_depth(1)
void NScript::CV_MurderTwistFinalScript::CMurderTwistAssassin::DoRemindingHeroToKillSheriff()
{
    TRetVoid _Fail_Val;
    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptGameResourceObjectMovieBase speech_movie;
        Game->StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        if (NextLine > 2) NextLine = 1;
        CCharString text = "TEXT_QST_B07_ASSASSIN_TASK_INCOMPLETE" + GFIntToCharString(NextLine);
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
    if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        ParentClass->WaitForEnflameReactionIfNecessary(Me);
        CScriptGameResourceObjectMovieBase speech_movie;
        Game->StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        if (Game->GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
            MyEntityHandle.Speak(Game->GetHero(), "TEXT_QST_B07_ASSASSIN_DOUBLE_CROSSED", GROUP_SELECT_NONE, false, true, false);
            while (MyEntityHandle.IsPerformingScriptTask()) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        ParentClass->AssassinState = ASSASSIN_STATE_2;
    }
}
#pragma inline_depth()
