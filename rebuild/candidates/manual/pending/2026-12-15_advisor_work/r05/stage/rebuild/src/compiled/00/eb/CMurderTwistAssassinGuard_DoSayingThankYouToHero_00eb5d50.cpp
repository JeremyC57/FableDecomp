// NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::DoSayingThankYouToHero() -- when the hero talks to the assassin guard: start a speech movie with the entities paused, speak the next of the two TEXT_QST_B07_HENCHMAN_THANKS<data><n> lines while the guard is alive, and wait for the speech to finish
// Leaf: ?DoSayingThankYouToHero@CMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB5D50. Identity: the direct call from the guard's Main 0x00EB55D0 and both PDB PUBLIC32 records
//   (Ego_r + FableWin `?DoSayingThankYouToHero@CMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ`: private member of the class
//   nested in NScript::CV_MurderTwistFinalScript). Advisor kit r05 (pass 33 g56b) respells the landed row from its row-local global class
//   (?DoSayingThankYouToHero@CMurderTwistAssassinGuard@@QAEXXZ, NAME_FIXES) onto engine/CV_MurderTwistFinalScript.h and the shared script headers
//   (body: Codex pass 33 respell unit 00eb5d50, read as data). Its callees now bind the spellings the tree already has at those addresses
//   (CScriptGameResourceObjectMovieBase dtor 0x006E7B80, CCountedPointer dtor 0x006E7AB0, CBaseObject dtor 0x0099A430, vftable 0x0126008C).
// Pick-any (EXTRA_RULES 2026-11-24, extended to respells by the 2026-12-15 ruling Q1): this TU emits ~CScriptGameResourceObjectMovieBase
//   (25 B, calls the PImp release 0x006E7AB0) and its ??_G (46 B) where retail 0x006E7B80 / 0x006E7BD0 are 66 / 87 B with the release expanded.
//   Both copies are object-identical (comdat_cmp: selection, bytes, relocation symbols) to landed 0x00D62480's; the ~ copy is leaf-called.
//   Every copy-EQ text moves this leaf: FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR (g59) and the generic
//   ~CCountedPointer<MovieBase> visible (no FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50; copies 66 / 87 B) both DIFFER(1121v1185).
//   Booked on the nf340 T3 lines (0x006E7B80, 0x006E7BD0); retail's one TU expands the release in the COMDAT and calls it in the leaf
//   (RULINGS Q1: the compile-order / inline-budget shape, waits for a non-forcing text or object mode).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_MAIN_PASS32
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


void NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::DoSayingThankYouToHero()
{
    TRetVoid _Fail_Val;
    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptGameResourceObjectMovieBase speech_movie;
        Game.StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        if (NextLine > 2) NextLine = 1;
        CCharString full_text_name = "TEXT_QST_B07_HENCHMAN_THANKS" + Me.GetDataString() + GFIntToCharString(NextLine);
        if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
            MyEntityHandle.Speak(Game.GetHero(), full_text_name, GROUP_SELECT_NONE, false, true, false);
            while (MyEntityHandle.IsPerformingScriptTask()) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        ++NextLine;
    }
    if ((Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
         (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") &&
          !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) &&
        !ParentClass.HasHeroEnflamedEntity(Me)) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptGameResourceObjectMovieBase speech_movie;
        Game.StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
            MyEntityHandle.Speak(Game.GetHero(), "TEXT_QST_B07_HENCHMAN_DOUBLE_CROSSED" + Me.GetDataString(), GROUP_SELECT_NONE, false, true, false);
            while (MyEntityHandle.IsPerformingScriptTask()) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        ParentClass.AssassinState = ASSASSIN_STATE_2;
    }
}
