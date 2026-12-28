// NScript::CQS_GuardianTrophyDealerInfoScript::CGTDI_Maze::Main() -- Maze in the Guild tells the hero about the trophy dealer: take him over, mark him on the mini-map and show the quest start screen; when the hero hits him (setup, hit-me and info cutscenes) or talks to him (setup and info cutscenes) give the trophy-dealer quest card, open the Witchwood teleporter, face him back, add the logbook entry, complete the quest and set PieceOver; then answer every later hit (on-hit and repeat lines) or talk (repeat line)
// Inline-budget: scoped #pragma inline_depth(0) (2 regions) -- (a) round the row-local CIsThingAlive ctor (FABLE_RETAIL_CPREDICATEBASE_NOVTABLE,
//   the landed predicate idiom of 0x00D62480 / 0x00D706E0 / 0x00D8BCD0): retail expands the predicate ctor but CALLS its nested CScriptThing copy
//   0x004ABE90 (0x00E27EB2) while it expands the by-value CScriptThing copy in the SetIsPushableByHero argument slot (0x00E27F90..0x00E27FAE;
//   FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY); (b) round the talk-arm `seh_hero` declaration: retail CALLS the implicit
//   CScriptGameResourceObjectScriptedThingBase ctor 0x007E72A0 there (0x00E28424) and expands it in the hit arm (0x00E28191..0x00E281A8)
//   and for seh_me (0x00E27EF7). No uniform flag splits (b): /d2inlT30..150 and /d2inlS5..20 on this source either call the copy-site,
//   expand the talk arm, or call the hit arm (T54..56: copy called, talk expanded; T57+: talk expanded; S16+: both arms expanded).
// Inline-budget: #pragma inline_depth(0) -- the first `return` in the main loop. Fable.exe calls the implicit ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0 at every exit; the class table
//   needs the body in sight (??_G 0x007E7520, 87 bytes, has it expanded). Without the pragma Main expands the call there (3659 v 3595 bytes).
// Leaf: ?Main@CGTDI_Maze@CQS_GuardianTrophyDealerInfoScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E27E90, 3595 bytes. Identity: CGTDI_Maze vtable slot .rdata 0x012E20A8 -> ?Main@CGTDI_Maze@CQS_GuardianTrophyDealerInfoScript@NScript@@EAEXXZ (Ego_r.pdb + FableWin.pdb). Layout: engine/CQS_GuardianTrophyDealerInfoScript.h (new; CGTDI_Maze 0x20, InitialAngle +0x1C). Callees: SetPredicate 0x00F35B10, ~CIsThingAlive 0x00E241B0, AddLogbookStoryEntry 0x00CBE87F (__fastcall), ScriptedThingBase operator= 0x008ABD10.
// The map's tree is only called here: Fable.exe calls _Rb_tree::clear 0x00CD3699 / ~map 0x00CDBFB0, whose _M_erase 0x00CD344A and ~pair 0x00CD27B4 are size-optimized code of another unit.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
// Fidelity: scaffolding, not retail (NF353 family port, T3 nf340 0x00CD3D2E): FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY keeps map::operator[]
//   declaration-only, so this TU no longer emits its map<CCharString,CScriptGameResourceObjectScriptedThingBase>::operator[] copy
//   (NEQ to retail 0x00CD3D2E: retail's is size-compiled, 118 bytes); the leaf is unchanged and calls the external symbol, which the
//   landed owner row 0x00CD3D2E defines under the same four-argument STLport spelling (NF350 respell).
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "stlport/fable_map.h"
#include "engine/CQS_GuardianTrophyDealerInfoScript.h"
#include "engine/CIsThingAlive.h"
#include "engine/fable_script_cutscene.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
void FABLE_FASTCALL AddLogbookStoryEntry(long index);                   // 0x00CBE87F
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif

void NScript::CQS_GuardianTrophyDealerInfoScript::CGTDI_Maze::Main()
{
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->SetThingHasInformation(Me, false, true, false);
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if (seh_me.IsValid())
        seh_me.Release();
    while (!Game->StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->EntitySetAsKillable(Me, false, true);
    Game->EntitySetAsDamageable(Me, false);
    Game->SetIsPushableByHero(Me, false);
    Game->KickOffQuestStartScreen(Game->GetActiveQuestName(), false, false);
    Game->MiniMapAddMarker(Me, "HUD_ORB_QUEST_CORE");
    for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating())
                return;
            Game->EntitySetThingAsAllyOfThing(Me, Game->GetHero());
            Game->EntitySetThingAsAllyOfThing(Game->GetHero(), Me);
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            if (seh_hero.IsValid())
                seh_hero.Release();
            while (!Game->StartScriptingEntity(Game->GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            if (seh_me.IsValid())
                seh_me.Release();
            while (!Game->StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
            cast["MAZE"] = seh_me;
            cast["HERO"] = seh_hero;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities pause(*Game);
            Game->FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_MAZE_TROPHY_INFO_SETUP", cast, 0, 0, false, false);
            RunCutsceneMacro("CS_MAZE_TROPHY_INFO_HITME", cast, 0, 0, false, true);
            RunCutsceneMacro("CS_MAZE_TROPHY_INFO", cast, 0, 0, false, true);
            Game->FixMovieSequenceCamera(false);
            break;
        }
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating())
                return;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            CScriptGameResourceObjectScriptedThingBase seh_hero;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            if (seh_hero.IsValid())
                seh_hero.Release();
            while (!Game->StartScriptingEntity(Game->GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            if (seh_me.IsValid())
                seh_me.Release();
            while (!Game->StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
            cast["MAZE"] = seh_me;
            cast["HERO"] = seh_hero;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities pause(*Game);
            Game->FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_MAZE_TROPHY_INFO_SETUP", cast, 0, 0, false, false);
            RunCutsceneMacro("CS_MAZE_TROPHY_INFO", cast, 0, 0, false, true);
            Game->FixMovieSequenceCamera(false);
            break;
        }
    }
    if (IsActiveThreadTerminating())
        return;
    Game->GiveHeroQuestCardDirectly("OBJECT_QUEST_CARD_FIND_TROPHY_DEALER", "V_TrophyDealer", false);
    Game->SetTeleporterAsActive(Game->GetThingWithScriptName("WitchwoodTeleporter"), true);
    Game->ClearThingHasInformation(Me);
    Game->MiniMapRemoveMarker(Me);
    Game->EntitySetFacingAngle(Me, InitialAngle, false);
    AddLogbookStoryEntry(130);
    Game->SetQuestAsCompleted(Game->GetActiveQuestName(), false, false, false);
    ParentClass.PieceOver = true;
    for (;;) {
        if (IsActiveThreadTerminating())
            return;
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating())
                return;
            Game->EntitySetThingAsAllyOfThing(Me, Game->GetHero());
            Game->EntitySetThingAsAllyOfThing(Game->GetHero(), Me);
            if (seh_me.IsValid())
                seh_me.Release();
            while (!Game->StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities pause(*Game);
            Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
            if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                seh_me.Speak(Game->GetHero(), "TEXT_QST_077_MAZE_ON_HIT", GROUP_SELECT_NONE, false, true, false);
                while (seh_me.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (IsActiveThreadTerminating())
                    return;
            }
            if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                seh_me.Speak(Game->GetHero(), "TEXT_QST_077_MAZE_REPEAT", GROUP_SELECT_NONE, false, true, false);
                while (seh_me.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (IsActiveThreadTerminating())
                    return;
            }
        }
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating())
                return;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities pause(*Game);
            Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
            if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                seh_me.Speak(Game->GetHero(), "TEXT_QST_077_MAZE_REPEAT", GROUP_SELECT_NONE, false, true, false);
                while (seh_me.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (IsActiveThreadTerminating())
                    return;
            }
        }
        Game->NewScriptFrame();
    }
}
