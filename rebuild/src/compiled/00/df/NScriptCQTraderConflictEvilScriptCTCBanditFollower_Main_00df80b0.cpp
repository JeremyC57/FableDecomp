// NScript::CQ_TraderConflictEvilScript::CTC_BanditFollower::Main() -- a friendly bandit following the hero in the trader-conflict (evil) quest: he joins the friendly bandits, follows the hero, speaks to him when talked to, warns on the first hit, and turns against the hero after a second hit or an attack on another bandit
// Leaf: ?Main@CTC_BanditFollower@CQ_TraderConflictEvilScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol8
// Inline-budget: `/Og-` with `#pragma optimize("g", on)` and `/d2vol8`, as in 0x00D0FE80. Measured 4 to 12: only 8 gives the function and every copy (7: two deleting destructors have 30
//   bytes for 87, 9: the function has 2298). Plain /O2 /Oy gives the function too, but leaves a copy of ~CIsThingAlive in the object that is not its home 0x00E241B0.
// Inline-budget: `#pragma inline_depth(0)` in EndMovie and ReleaseMovie; the movie object ended by hand is scaffolding. Fable.exe calls ~CScriptGameResourceObjectMovieBase 0x006E7B80
//   at 0x00DF8854 and has it expanded at the two other exits, with the release of PImp 0x006E7AB0 at 0x00DF8474 and 0x00DF881C; with a plain local variable VC7.1 does not give both.
//   Each pragma measured alone with the flags above: without the one in EndMovie 2066 bytes, without the one in ReleaseMovie 2074.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DF80B0, 2004 bytes (+ int3 padding).
// Identity: slot 1 of the class table 0x012DE92C, which the class's own Alloc 0x00DF7F90 stores; virtual and private in Ego_r.pdb and FableWin.pdb.
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840 (the CIsThingAlive predicate, vtable 0x012C32F0), SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, CBaseObject
//   0x0099A380 / 0x0099A430, the scripted handle's IsValid 0x00CD23B9 / Release 0x00CD2770 / GetScriptThing 0x007E7490 / Speak 0x007E7390 / IsPerformingScriptTask 0x007E7450 /
//   dtor 0x007E74D0, CCharString 0x0099EBF0 / 0x0099EAE0, IsDistanceBetweenThingsUnder 0x00CBE2FF; CScriptThing slots 21, 27, 41, 42; CGameScriptInterface slots 7, 8, 70, 77, 108,
//   229, 230, 238, 264, 325, 350, 364, 365, 366, 370, 379, 451, 465, 599, 600, 601, 655.
// Layout: engine/CQ_TraderConflictEvilScript.h (ParentClass +0x14, HitWarning +0x1C, SetAgainstHero +0x1D; the quest's QuestStartScreened +0x60, MissionSucceeded +0x68, HeroAttackedBandit +0x69).
#ifdef _MSC_VER
#pragma optimize("g", on)
#endif
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_TRADERCONFLICTEVIL_BANDITFOLLOWER_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_compiler.h"
#include <new>
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/EScriptAIPriority.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/CIsThingAlive.h"
#include "engine/CRGBColour.h"
#include "engine/fable_script_distance.h"
#include "engine/CQ_TraderConflictEvilScript.h"

// Fidelity: scaffolding, not retail. The function ends the movie object by hand. Fable.exe calls the complete destructor ~CScriptGameResourceObjectMovieBase
// 0x006E7B80 at one exit and expands it at the others, where it calls the release of PImp 0x006E7AB0. One helper for each; the calls in them stay calls.
typedef CScriptGameResourceObjectMovieBase MovieBase;
static FABLE_FORCEINLINE void EndMovie(MovieBase& movie)
{
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    movie.MovieBase::~MovieBase();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
static FABLE_FORCEINLINE void ReleaseMovie(MovieBase& movie)
{
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    movie.PImp.CCountedPointer<MovieBase>::~CCountedPointer();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
static FABLE_FORCEINLINE void EndMovieExpanded(MovieBase& movie)
{
    ReleaseMovie(movie);
    movie.CScriptGameResourceObjectBase::~CScriptGameResourceObjectBase();
}

void NScript::CQ_TraderConflictEvilScript::CTC_BanditFollower::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    CScriptGameResourceObjectScriptedThingBase scripted;
    Game.EntityAttachToScript(Me, Game.GetActiveQuestName());
    Game.EntitySetInFaction(Me, "FACTION_BANDITS_FRIENDLY");
    Game.MiniMapAddMarker(Me, "HUD_ORB_GREEN_SMALL");
    Game.EntitySetThingAsAllyOfThing(Me, Game.GetHero());
    Game.EntitySetThingAsAllyOfThing(Game.GetHero(), Me);
    Game.EntitySetAsMirroringHeroEnemyRelationsWhileFollowing(Me, false);
    while (!ParentClass.QuestStartScreened) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    Game.EntityFollowThing(Me, Game.GetHero(), 1.0f, true);
    Game.AddQuestInfoBarHealth(Me, CRGBColour(255, 0, 0, 255), "HUD_QUEST_ICON_BANDIT", 1.0f);
    while (!ParentClass.MissionSucceeded) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
        bool talkedTo = !SetAgainstHero && Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO");
        if (talkedTo) {
            if (IsActiveThreadTerminating()) return;
            if (scripted.IsValid())
                scripted.Release();
            while (!Game.StartScriptingEntity(Me, scripted, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return;
            }
            if (IsActiveThreadTerminating()) return;
            // The storage is ours: the three exits end the movie object differently in Fable.exe, called at 0x00DF8854, expanded at 0x00DF8474 and 0x00DF881C.
            unsigned long movie_storage[sizeof(MovieBase) / sizeof(unsigned long)];
            MovieBase& speech_movie = *new (movie_storage) MovieBase;
            Game.StartMovieSequence("", speech_movie);
            CGameScriptInterfaceBase& game = Game;
            game.PauseAllNonScriptedEntities(true);
            if (Game.GetHealth(scripted.GetScriptThing()) > 0.0f) {
                scripted.Speak(Game.GetHero(), "TEXT_QST_B12_OPENING_BANDIT_ON_SPEAK_TO", GROUP_SELECT_RANDOM_NO_REPEAT, false, true, false);
                while (scripted.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) {
                        game.PauseAllNonScriptedEntities(false);
                        EndMovieExpanded(speech_movie);
                        return;
                    }
                }
                if (IsActiveThreadTerminating()) {
                    game.PauseAllNonScriptedEntities(false);
                    EndMovie(speech_movie);
                    return;
                }
            }
            game.PauseAllNonScriptedEntities(false);
            EndMovieExpanded(speech_movie);
        }
        bool hitByHero = !SetAgainstHero
                      && (Me.MsgIsHitBy("SCRIPT_NAME_HERO")
                          || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                              && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")));
        if (hitByHero) {
            if (IsActiveThreadTerminating()) return;
            if (!HitWarning) {
                if (IsActiveThreadTerminating()) return;
                long conversation = Game.AddNewConversation(Me, false, false);
                Game.AddPersonToConversation(conversation, Game.GetHero());
                Game.AddLineToConversation(conversation, "TEXT_QST_B12_BANDIT_FOLLOWER_ON_HIT_10", false, Me, Game.GetHero());
                HitWarning = true;
            }
            else if (!ParentClass.HeroAttackedBandit) {
                if (IsActiveThreadTerminating()) return;
                CScriptThing fighter = Game.GetNearestWithScriptName(Me, "TC_BanditFighter");
                if (IsDistanceBetweenThingsUnder(Me, fighter, 15.0f)) {
                    if (IsActiveThreadTerminating()) return;
                    ParentClass.HeroAttackedBandit = true;
                }
                Game.EntityStopFollowing(Me);
                Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                Game.EntityUnsetThingAsAllyOfThing(Me, Game.GetHero());
                Game.EntityUnsetThingAsAllyOfThing(Game.GetHero(), Me);
                SetAgainstHero = true;
            }
        }
        if (!SetAgainstHero && ParentClass.HeroAttackedBandit && IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 15.0f)) {
            if (IsActiveThreadTerminating()) return;
            long conversation = Game.AddNewConversation(Me, false, false);
            Game.AddPersonToConversation(conversation, Game.GetHero());
            Game.AddLineToConversation(conversation, "TEXT_QST_B12_BANDIT_FOLLOWER_SEEKING_REVENGE_10", false, Me, Game.GetHero());
            Game.EntityStopFollowing(Me);
            Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
            Game.EntityUnsetThingAsAllyOfThing(Me, Game.GetHero());
            Game.EntityUnsetThingAsAllyOfThing(Game.GetHero(), Me);
            SetAgainstHero = true;
        }
    }
    if (IsActiveThreadTerminating()) return;
    Game.RemoveThing(Me, false, true);
}