// 00eb5750 NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::DoAskingHeroToTalkToAssassin
// Leaf: ?DoAskingHeroToTalkToAssassin@CMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EB5750, 1536 bytes, thiscall. Identity: Ego_r.pdb + FableWin.pdb
//   ?DoAskingHeroToTalkToAssassin@CMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ.
// The guard answers the hero: on being talked to, a busy line (numbered 1..2 once spoken to) inside a movie sequence with the
//   non-scripted entities paused; on being hit (or hit by a non-healing special ability) while not set alight by the hero, an
//   attacked line. Retail 0x00EB5AC6 calls the counted movie-handle release 0x006E7AB0 out of line: the declaration-only
//   specialization is in engine/CScriptGameResourceObjectMovieBase.h under FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50.
// Pick-any: the object's ~CScriptGameResourceObjectMovieBase copy (25 bytes, leaf-referenced) differs from retail 0x006E7B80 (66) and
//   is identical (bytes, relocations, pick-any) to the copies landed 0x00D62480 and 0x00ED8680 emit (2026-11-24 decision; T3 nf340
//   0x006E7B80 line: add 0x00EB5750 as an emitter). Every other copy reads EQ under pk_all and pickany_vs_retail.py.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26
#define FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CV_MurderTwistFinalScript.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/TRetVoid.h"
#include "engine/fable_script_text.h"

namespace NScript {
void CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::DoAskingHeroToTalkToAssassin()
{
    TRetVoid _Fail_Val;
    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptGameResourceObjectMovieBase speech_movie;
        Game.StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        if (HasBeenSpokenTo) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (NextLine > 2) NextLine = 1;
            CCharString full_text_name = "TEXT_QST_B07_HENCHMAN_BUSY" + Me.GetDataString() + GFIntToCharString(NextLine);
            if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
                MyEntityHandle.Speak(Game.GetHero(),full_text_name,GROUP_SELECT_NONE,false,true,false);
                while (MyEntityHandle.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            ++NextLine;
        } else {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
                MyEntityHandle.Speak(Game.GetHero(),"TEXT_QST_B07_HENCHMAN_BUSY" + Me.GetDataString(),GROUP_SELECT_NONE,false,true,false);
                while (MyEntityHandle.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            HasBeenSpokenTo = true;
        }
    }
    if ((Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
        (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") &&
         !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) &&
        !ParentClass.HasHeroEnflamedEntity(Me)) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptGameResourceObjectMovieBase speech_movie;
        Game.StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        if (NextLine > 2) NextLine = 1;
        CCharString full_text_name = "TEXT_QST_B07_HENCHMAN_ATTACKED" + Me.GetDataString() + GFIntToCharString(NextLine);
        if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
            MyEntityHandle.Speak(Game.GetHero(),full_text_name,GROUP_SELECT_NONE,false,true,false);
            while (MyEntityHandle.IsPerformingScriptTask()) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        ++NextLine;
    }
}
}
