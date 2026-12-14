// Leaf: ?DoSayingThankYouToHero@CMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Flags: /O2 /Oy /W3
// Identity: direct call from the original guard Main and both PDB PUBLIC32 records.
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
