// NScript::CQ_PrisonRaceScript::CPrisonRaceStartingGuard::Main() -- the prison-race starting guard's entity thread: take scripting
//   control, play the race introduction cutscene (the short one after the first race) inside a movie with the entities paused and mark
//   the race started, then each frame answer a hero's hit (the healing spell excepted) by fighting him until 20 quiet ticks pass and
//   running back home; every wait polls thread termination
// Leaf: ?Main@CPrisonRaceStartingGuard@CQ_PrisonRaceScript@NScript@@EAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DDD430, 2044 bytes (4 INT3 bytes follow before CQ_PrisonRaceScript::Alloc 0x00DDDC30), thiscall.
//   Identity (two sources): Ego_r.pdb and FableWin.pdb PUBLIC32 ?Main@CPrisonRaceStartingGuard@CQ_PrisonRaceScript@NScript@@EAEXXZ;
//   vftable 0x012DCA48 of the registered allocator 0x00DDC500.
// Text: Codex pass 32 unit (pending/2026-12-11_codex_pass32_return/t1b/00ddd430), read as text; no scaffolding helper, no pragma.
// Inferred: `if (false) {} else for (;; Game.NewScriptFrame())` is the constant-false prefix and frame increment FableWin's line records
//   show at +0x4A4 (Codex pass 32 PROBES).
// Pick-any: the object's ~CScriptGameResourceObjectMovieBase copy (25 bytes, leaf-referenced) and its ??_G (46 bytes) differ from
//   retail 0x006E7B80 (66) / 0x006E7BD0 (87) and are identical (bytes, relocations, selection) to the copies landed 0x00D62480 and
//   0x00ED8680 emit (2026-11-24 decision; T3 nf340 0x006E7B80 / 0x006E7BD0 lines). The copy-EQ text (without the shared movie-cleanup
//   declaration FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31) gives both 66 / 87-byte copies but moves Main to 2012 / 2044 bytes.
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EHeroAbility.h"
#include "engine/EScriptEntityMoveType.h"
#include "engine/EMusicSetType.h"
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_GUARD_PASS27
#include "engine/fable_script_distance.h"
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN

#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_MAIN
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CScriptGameResourceObjectMovieBase;
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_PrisonRaceScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CTimer.h"
#include "engine/C3DVector.h"
#include "engine/fable_script_cutscene.h"
#include "stlport/fable_map.h"
extern CGameScriptInterfaceBase* pDSTGame; // 0x0143E8F8
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
inline CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }

inline bool CTimer::operator>(long time) const { return GetTime() > time; }

void NScript::CQ_PrisonRaceScript::CPrisonRaceStartingGuard::Main()
{
    TRetVoid _Fail_Val;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if (seh_me.IsValid())
        seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    Game.EntityForceToLookAtNothing(Me);
    Game.EntitySheatheWeapons(Me, false);
    {
        CScriptGameResourceObjectScriptedThingBase seh_hero;
        Game.StartScriptingEntity(Game.GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_hero;
        mymap["GUARD"] = seh_me;
        CScriptGameResourceObjectMovieBase speech_movie;
        Game.StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        Game.FixMovieSequenceCamera(true);
        if (PMasterData->PrisonRaceNumber >= 1) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            RunCutsceneMacro("CS_PRISON_RACE_INTRO_SHORT", mymap, 0, 0, false, true);
        }
        else {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            RunCutsceneMacro("CS_PRISON_RACE_INTRO", mymap, 0, 0, false, true);
        }
        Game.FixMovieSequenceCamera(false);
        RunCutsceneMacro("CS_PRISON_RACE_INTRO_END", mymap, 0, 0, false, false);
        ParentClass.RaceStarted = true;
    }
    Game.OverrideMusic(MUSIC_SET_ARENA_FIGHT, false, false);
    if (false) {} else for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
            (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (seh_me.IsValid())
                seh_me.Release();
            Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
            CTimer attack_timer;
            attack_timer = 20;
            while (attack_timer > 0) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
                    (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    attack_timer = 20;
                }
            }
            Game.ClearThingBestEnemyTarget(Me);
            if (seh_me.IsValid())
                seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            float local_range = 0.0f;
            C3DVector local_position = Me.GetHomePos();
            EScriptEntityMoveType local_movetype = ENTITY_MOVE_RUN;
            while (IsDistanceFromThingToPositionOver(seh_me.GetScriptThing(), local_position, local_range + 2.0f)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                seh_me.MoveToPosition(local_position, local_range, local_movetype, false, true);
                while (seh_me.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
        }
    }
}
