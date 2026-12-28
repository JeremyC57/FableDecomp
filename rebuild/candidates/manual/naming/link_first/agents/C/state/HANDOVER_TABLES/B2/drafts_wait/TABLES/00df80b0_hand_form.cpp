#define FABLE_RETAIL_PRISON_EVENT_PASS33
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#ifdef _MSC_VER
#pragma optimize("g", on)
#endif
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_TRADERCONFLICTEVIL_BANDITFOLLOWER_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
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
            unsigned long movie_storage[sizeof(CScriptGameResourceObjectMovieBase) / sizeof(unsigned long)];
            CScriptGameResourceObjectMovieBase& speech_movie = *new (movie_storage) CScriptGameResourceObjectMovieBase;
            Game.StartMovieSequence("", speech_movie);
            CGameScriptInterfaceBase& game = Game;
            game.PauseAllNonScriptedEntities(true);
            if (Game.GetHealth(scripted.GetScriptThing()) > 0.0f) {
                scripted.Speak(Game.GetHero(), "TEXT_QST_B12_OPENING_BANDIT_ON_SPEAK_TO", GROUP_SELECT_RANDOM_NO_REPEAT, false, true, false);
                while (scripted.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) {
                        game.PauseAllNonScriptedEntities(false);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        speech_movie.PImp.CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                        speech_movie.CScriptGameResourceObjectBase::~CScriptGameResourceObjectBase();
                        return;
                    }
                }
                if (IsActiveThreadTerminating()) {
                    game.PauseAllNonScriptedEntities(false);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    speech_movie.CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    return;
                }
            }
            game.PauseAllNonScriptedEntities(false);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            speech_movie.PImp.CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            speech_movie.CScriptGameResourceObjectBase::~CScriptGameResourceObjectBase();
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