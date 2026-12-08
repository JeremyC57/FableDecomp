// 00ddd430 NScript::CQ_PrisonRaceScript::CPrisonRaceStartingGuard::Main
// Leaf: ?Main@CPrisonRaceStartingGuard@CQ_PrisonRaceScript@NScript@@EAEXXZ
// Grade: DIFFER(1852v2044) (b0; b1 adds FableWin's double-NOT wait test, same bytes and vectors) -- every callee on the c2 heuristic path (compiled before Main); retail needs ~CScriptGameResourceObjectMovieBase / STB operator= on the budget path (see BLOCKED.md)
// Body: FableWin.pdb ?Main@CPrisonRaceStartingGuard (0x03877180): TRetVoid returns, for-scope main loop, timer > 0.
#define FABLE_RETAIL_BANDIT_FORGER_TIMER_PASS31
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#include "engine/CTimer.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "engine/EScriptAIPriority.h"
#include "engine/EHeroAbility.h"
#include "engine/EMusicSetType.h"
#include "engine/EScriptEntityMoveType.h"
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_GUARD_PASS27
#include "engine/fable_script_distance.h"
#include "engine/fable_script_cutscene.h"
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_MAIN
#include "engine/CQ_PrisonRaceScript.h"
inline bool CTimer::operator>(long seconds) const { return GetTime() > seconds; }

#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0) { } else for
#endif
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
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
        cast["HERO"] = seh_hero;
        cast["GUARD"] = seh_me;
        CScriptGameResourceObjectMovieBase movie;
        Game.StartMovieSequence("", movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        Game.FixMovieSequenceCamera(true);
        if (PMasterData->PrisonRaceNumber >= 1) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            RunCutsceneMacro("CS_PRISON_RACE_INTRO_SHORT", cast, 0, 0, false, true);
        }
        else {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            RunCutsceneMacro("CS_PRISON_RACE_INTRO", cast, 0, 0, false, true);
        }
        Game.FixMovieSequenceCamera(false);
        RunCutsceneMacro("CS_PRISON_RACE_INTRO_END", cast, 0, 0, false, false);
        ParentClass.RaceStarted = true;
    }
    Game.OverrideMusic(MUSIC_SET_ARENA_FIGHT, false, false);
    for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
            (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (seh_me.IsValid())
                seh_me.Release();
            Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
            CTimer timer;
            timer = 20;
            while (timer > 0) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
                    (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    timer = 20;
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
            C3DVector home = Me.GetHomePos();
            while (IsDistanceFromThingToPositionOver(seh_me.GetScriptThing(), home, 2.0f)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                seh_me.MoveToPosition(home, 0.0f, (EScriptEntityMoveType)1, false, true);
                while (!(!seh_me.IsPerformingScriptTask())) {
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
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif
