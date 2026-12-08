// NScript::CQ_EndGameFocalSitesScript::CBattleMinion::Main() -- keep the minion alive-predicated, spawn FadeCreatureUp on it, join the monsters, face the hero and wait until the hero is 18 units away, then fade out and kill it
// Leaf: ?Main@CBattleMinion@CQ_EndGameFocalSitesScript@NScript@@EAEXXZ
// Flags: /O2 /Oy
// Inline-budget: retail expands the by-value script thing but calls the member copy in the spawned function and predicate.
// Pick-any: ??1CIsThingAlive (14 B, retail 0x00E241B0 84 B) and the vtable-reached ??_GCIsThingAlive (39 B, retail 0x00CDF160 45 B) are
//   object-identical (bytes, relocation symbols, selection) to the copies the landed 0x00DA7830 and 0x00DA7D30 emit; every copy-EQ profile
//   measured in pending/2026-12-02_park50/research/00d2d1a0/physical-fixture/PROFILES.tsv changes this leaf (626/627/684/560 bytes;
//   measured on park50's source, which differs from this one only in the spawned-function ??_G).
//   The spawned-function ??_G (40 B, 0x00D2D6D0), SuspendableProcess (0x00D2D530), ??_GCScriptThing (87 B) and ~CScriptThing are EQ.
#include "fable_compiler.h"
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CSPAWNEDFUNC1_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTRESOURCE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_END_GAME_BATTLE_MINION_PASS29
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_BATTLE_MINION_MEMBERS
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include <stdlib.h>
#include "engine/CQ_EndGameFocalSitesScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
#include "engine/CIsThingAlive.h"
namespace NScript {
void CQ_EndGameFocalSitesScript::CBattleMinion::Main()
{
    TRetVoid _Fail_Val;
    // The compiled script consumes a random number before setting its predicate.
    (void)rand();
    CScriptGameResourceObjectScriptedThingBase seh_me;
    SetPredicate(CIsThingAlive(Me));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CQ_EndGameFocalSitesScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("FadeCreatureUp"), 0, &ParentClass,
            &CQ_EndGameFocalSitesScript::FadeCreatureUp, Me),
        CCharString(""));
    Game.EntitySetInFaction(Me, "FACTION_MONSTERS");
    Game.EntitySetFacingAngleTowardsThing(Me, Game.GetHero(), true);
    while (IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 18.0f)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    FadeOutAndKillEntity(Me, 0.2f, true, true);
}
}   // namespace NScript