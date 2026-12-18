// NScript::CQ_HobbeToothContestScript::COrchardFarmFarmer::Main() -- the Hobbe-tooth orchard farmer's entity thread: take scripting
//   control, then chat with the hero on a timer, react to the hero's hits (the healing spell excepted) inside a speech movie with the
//   entities paused, and play his three random idle animations; every wait polls thread termination
// Leaf: ?Main@COrchardFarmFarmer@CQ_HobbeToothContestScript@NScript@@EAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D9C680, 2048 bytes, thiscall. Identity (two sources): Ego_r.pdb and FableWin.pdb PUBLIC32
//   ?Main@COrchardFarmFarmer@CQ_HobbeToothContestScript@NScript@@EAEXXZ; vftable 0x012D6B64 of the registered allocator 0x00D9C560.
// Text: Codex pass 32 unit (pending/2026-12-11_codex_pass32_return/t1b/00d9c680), read as text; no scaffolding helper, no pragma.
//   FableWin's record of Main names its eight locals (_Fail_Val, seh_me, FarmerChat, FarmerTimer, speech_movie, PauseMyEntitiesPlease,
//   QuickTimer, Conversation), which the text keeps.
// Pick-any: the object's ~CScriptGameResourceObjectMovieBase copy (25 bytes, leaf-referenced at +0x7E0) and its ??_G (46 bytes) differ from
//   retail 0x006E7B80 (66) / 0x006E7BD0 (87) and are identical (bytes, relocations, selection) to the copies landed 0x00D62480 emits
//   (2026-11-24 decision; T3 nf340 0x006E7B80 / 0x006E7BD0 lines). The copy-EQ text (without the shared movie-cleanup declaration
//   FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31) gives both 66 / 87-byte copies but moves Main to 2015 / 2048 bytes.
// The original movie cleanup has two counted-pointer destructor calls and one
// complete movie destructor call. The shared declaration selects both forms.
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_HobbeToothContestScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/TRetVoid.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/fable_script_animation_defaults.h"
#include "engine/fable_script_distance.h"
#include <stdlib.h>

#define FARMER_CANCEL if (IsActiveThreadTerminating()) return _Fail_Val.Return()
#define FARMER_HIT (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || \
     (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && \
      !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")))
#define FARMER_ANIMATION(name) seh_me.PlayAnimation(name, false, false, false, true, \
                         NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false)

void NScript::CQ_HobbeToothContestScript::COrchardFarmFarmer::Main()
{
    TRetVoid _Fail_Val;
    while (!ParentClass.CS_IntroDone) {
        Game.NewScriptFrame();
        FARMER_CANCEL;
        if (FARMER_HIT) {
            FARMER_CANCEL;
            ParentClass.WhisperOrFarmerHit = true;
            Game.EntitySetInFaction(Me, "FACTION_HERO");
        }
    }
    FARMER_CANCEL;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if (seh_me.IsValid())
        seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        FARMER_CANCEL;
    }
    FARMER_CANCEL;
    Game.MiniMapRemoveMarker(Me);
    CTimer FarmerTimer;
    bool FarmerChat = false;
    while (!ParentClass.CS_OutroBegin) {
        Game.NewScriptFrame();
        FARMER_CANCEL;
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            FARMER_CANCEL;
            FarmerChat = true;
        }
        if (FarmerChat) {
            FARMER_CANCEL;
            FarmerChat = false;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                seh_me.Speak(Game.GetHero(), "TEXT_QST_035_FARMER_CHAT", GROUP_SELECT_NONE, false, true, false);
                while (!(!seh_me.IsPerformingScriptTask())) {
                    Game.NewScriptFrame();
                    FARMER_CANCEL;
                }
                FARMER_CANCEL;
            }
        }
        if (FARMER_HIT) {
            FARMER_CANCEL;
            Game.EntitySetInFaction(Me, "FACTION_HERO");
        }
        if (FarmerTimer.GetTime() <= 0 && IsDistanceBetweenThingsUnder(Game.GetHero(), Me, 5.5f)) {
            FARMER_CANCEL;
            Game.EntitySetFacingAngleTowardsThing(Me, Game.GetHero(), false);
            CTimer QuickTimer;
            QuickTimer = 2;
            while (!FarmerChat && QuickTimer.GetTime() > 0) {
                Game.NewScriptFrame();
                FARMER_CANCEL;
                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    FARMER_CANCEL;
                    FarmerChat = true;
                }
            }
            FARMER_CANCEL;
            if (!FarmerChat) {
                FARMER_CANCEL;
                switch (rand() % 3) {
                case 0: FARMER_ANIMATION("ST_OPINION_DISAPPROVAL_POINTING_AWAY_GET_OUT"); break;
                case 1: FARMER_ANIMATION("ST_OPINION_DISAPPROVAL_SHAKE_FIST"); break;
                case 2: FARMER_ANIMATION("ST_OPINION_DISAPPROVAL_DISMISSING_HAND_SWIPE"); break;
                }
                FarmerTimer = 15;
                long Conversation = Game.AddNewConversation(Me, false, false);
                Game.AddPersonToConversation(Conversation, Game.GetHero());
                Game.AddLineToConversation(Conversation, "TEXT_QST_035_FARMER_ASIDE", false, Me, Game.GetHero());
            }
        }
    }
    FARMER_CANCEL;
    if (seh_me.IsValid())
        seh_me.Release();
}
